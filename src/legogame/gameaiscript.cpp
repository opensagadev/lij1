// legogame/gameaiscript.cpp: ported from saga-pc.
#define _CRT_SECURE_NO_DEPRECATE
#include "gameapi/ai/aisys/gameaiscript.h"
#include "gameapi/part.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/actions/combat/hits.h"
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

/* AISYS PC callbacks. */

/* AISYS callback family: seven-argument callbacks. */
extern "C" i32 TagCharacter(GAMEOBJECT *, GAMEOBJECT *, i32);
extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;
u32 LEGO_AIPATHCNX_REQUIRESPERMISSION = 0;
u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0;
u32 LEGO_AIPATHCNX_JUMP_NOW = 0;
u32 LEGO_AIPATHCNX_DONT_JUMP_NOW = 0;

GAMEOBJECT *GetNamedGameObject(void *sys, char *name) {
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

static u32 ParseAIPathCnxFlag(char *name) {
    u32 flag;
    if (StartupGameFlag0 != 0) {
        flag = AIPathParseIndyFlag(name);
    } else if (StartupGameFlag1 != 0) {
        flag = AIPathParseStarWarsFlag(name);
    } else {
        flag = AIPathParseBatmanFlag(name);
    }
    if (flag != 0) {
        return flag;
    }
    if (NuStrICmp(name, "BLOCK") == 0) {
        return 0x80000000;
    }
    if (NuStrICmp(name, "BIGJUMP") == 0) {
        return LEGO_AIPATHCNX_BIGJUMP;
    }
    if (NuStrICmp(name, "REQUIRESPERMISSION") == 0) {
        return LEGO_AIPATHCNX_REQUIRESPERMISSION;
    }
    if (NuStrICmp(name, "NO_DESTINATION_CHECK") == 0) {
        return LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
    }
    return 0;
}

extern "C" i32 Action_CanHitForceObjects(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                         f32 param_6) {
    i32 index;
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    object->portal_flags |= APIOBJECT_CAN_HIT_FORCE_OBJECTS;
    if (param_4 != 0) {
        for (index = 0; index < param_4; ++index) {
            if (NuStrICmp(params[index], "FALSE") == 0) {
                object->portal_flags &= ~APIOBJECT_CAN_HIT_FORCE_OBJECTS;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_AlwaysBackFlip(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    object->portal_flags |= APIOBJECT_ALWAYS_BACK_FLIP;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->portal_flags &= ~APIOBJECT_ALWAYS_BACK_FLIP;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_PlayerSpeederHack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                        f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    object->flags_ef8_word |= APIOBJECT_PLAYER_SPEEDER_HACK;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags_ef8_word &= ~APIOBJECT_PLAYER_SPEEDER_HACK;
            }
        }
    }
    return 1;
}

i32 Action_SetAnimSpeedMul(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params, i32 first_time,
                           f32 elapsed) {
    GAMEOBJECT *object;
    f32 multiplier;
    f32 minimum;
    f32 maximum;
    f32 product;
    char *value;
    i32 index;

    multiplier = 1.0f;
    minimum = 0.0f;
    maximum = 1000000000.0f;
    if (packet != NULL && packet->owner != NULL && ((APIOBJECT *)packet->owner)->owner != NULL) {
        object = ((APIOBJECT *)packet->owner)->owner;
        if (num_params != 0) {
            for (index = 0; index < num_params; index++) {
                value = NuStrIStr(params[index], "value=");
                if (value != NULL) {
                    object->animation_speed_multiplier = AIParamToFloat(processor, value + 6);
                } else if ((value = NuStrIStr(params[index], "multiply_by=")) != NULL) {
                    multiplier = AIParamToFloat(processor, value + 12);
                } else if ((value = NuStrIStr(params[index], "max=")) != NULL) {
                    maximum = AIParamToFloat(processor, value + 4);
                } else if ((value = NuStrIStr(params[index], "min=")) != NULL) {
                    minimum = AIParamToFloat(processor, value + 4);
                }
            }
            if (multiplier != 1.0f) {
                product = object->animation_speed_multiplier * multiplier;
                object->animation_speed_multiplier = product;
                if (maximum < product) {
                    object->animation_speed_multiplier = maximum;
                } else if (minimum > product) {
                    object->animation_speed_multiplier = minimum;
                }
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CatchUpForbidden(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "character=");
                if (s != 0) {
                    obj = GetNamedGameObjectInl(sys, s + 10);
                } else if (NuStrICmp(args[i], "FALSE") == 0) {
                    on = 0;
                }
            }
        }
        if (obj != 0) {
            obj->catch_up_forbidden = on;
        }
    }
    return 1;
}

i32 Action_SetTaggable(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time, f32 delta) {
    GAMEOBJECT *object;
    GAMEOBJECT *target = NULL;
    char *value;
    i32 index;
    i32 disabled = 0;
    object = NULL;
    if (first_time) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            object = packet->owner->objptr;
        }
        if (count > 0) {
            for (index = 0; index < count; ++index) {
                value = NuStrIStr(params[index], "character=");
                if (value != NULL) {
                    object = GetNamedGameObject(system, value + 10);
                } else if ((value = NuStrIStr(params[index], "tag_to=")) != NULL) {
                    target = GetNamedGameObject(system, value + 7);
                } else if (NuStrICmp(params[index], "FALSE") == 0) {
                    disabled = 1;
                }
            }
        }
        if (object != NULL) {
            if (disabled && (object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
                if (object->player.takeover_source != NULL) {
                    ReleaseTakeOver(object, 0);
                } else if (TagCharacter(object, target, 0) == 0) {
                    disabled = 0;
                }
                SetPlayer();
            }
            object->player.tag_flags = (object->player.tag_flags & ~APIOBJECT_TAG_DISABLED) | ((disabled << 1) & 2U);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CannotDropIn(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if ((s = NuStrIStr(args[i], "tag_to=")) != 0) {
                GetNamedGameObjectInl(sys, s + 7);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->cannot_drop_in = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_NotWithParty(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->not_with_party = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanAttack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->can_attack = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_TakeDamage(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                 f32 dt) {
    GAMEOBJECT *obj = NULL;
    GAMEOBJECT *hitter = NULL;
    AIAREA *area = NULL;
    i32 damage = 1;
    i32 set = 0;
    if (first_time) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            obj = packet->owner->objptr;
        }
        if (param_count > 0) {
            for (i32 i = 0; i < param_count; i++) {
                char *value;
                if ((value = NuStrIStr(params[i], "character=")) != NULL) {
                    obj = GetNamedGameObjectInl(sys, value + 10);
                } else if ((value = NuStrIStr(params[i], "hitter=")) != NULL) {
                    hitter = GetNamedGameObjectInl(sys, value + 7);
                } else if ((value = NuStrIStr(params[i], "damage=")) != NULL) {
                    damage = (i32)AIParamToFloat(process, value + 7);
                } else if ((value = NuStrIStr(params[i], "PlayersInTriggerArea=")) != NULL) {
                    area = AISysFindArea(WORLD->ai_sys, value + 21);
                } else if (NuStrIStr(params[i], "opponent") != NULL) {
                    if (packet != NULL && packet->opponent != NULL && packet->opponent->owner != NULL) {
                        obj = packet->opponent->owner;
                        if (packet->owner != NULL && packet->owner->objptr != NULL) {
                            hitter = packet->owner->objptr;
                        }
                    }
                } else if ((value = NuStrIStr(params[i], "set=")) != NULL) {
                    set = (i32)AIParamToFloat(process, value + 4);
                    if (set < 0 || set > 16) {
                        set = 0;
                    }
                }
            }
        }
        if (set != 0) {
            GAMEOBJECT *o = Obj;
            for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
                if ((o->flags_1fc_word & 1) && o->ai_packet.creature_set == set) {
                    ObjHitObj(hitter, o, damage, 0, 0, 1);
                }
            }
        } else if (area != NULL) {
            for (i32 i = 0; i < PLAYERCOUNT; i++) {
                GAMEOBJECT *p = Player[i];
                if (p != NULL && (p->flags_1fc_word & 1) && (p->flags_1fc_word & 0x1000) && p->dead == 0 && (p->flags_1fc_word & 0x80) &&
                    (p->ai_area_bits & ((u64)1 << (area - area->system->areas))) != 0) {
                    ObjHitObj(hitter, p, damage, 0, 0, 1);
                    NewRumble(p->player.pad->bound_pad, 0.5f, 0);
                    NewBuzz(p->player.pad->bound_pad, 0.1f, 0);
                }
            }
        } else if (obj != NULL) {
            ObjHitObj(hitter, obj, damage, 0, 0, 1);
        }
    }
    return 1;
}

i32 Action_TagCharacter(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time, f32 delta) {
    GAMEOBJECT *object;
    GAMEOBJECT *target = NULL;
    APIOBJECT *found;
    char *value;
    i32 index;
    object = NULL;
    if (!first_time) {
        return 1;
    }
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    if (count == 0) {
        return 1;
    }
    for (index = 0; index < count; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            found = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 10) : NULL;
            object = found != NULL ? found->owner : NULL;
        } else if ((value = NuStrIStr(params[index], "tag_to=")) != NULL) {
            found = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 7) : NULL;
            target = found != NULL ? found->owner : NULL;
        }
    }
    if (object != NULL) {
        TagCharacter(object, target, 0);
        SetPlayer();
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_UseForce(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 count, i32 first, f32 dt) {
    GAMEOBJECT *object;
    i32 triggered_by_hit = 0;
    i32 candidate_count = 0;
    GIZFORCE *force;

    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    object = packet->owner->objptr;

    if (first != 0) {
        process->action_data_3 = 0;
        {
            GIZFORCE *candidates[16];
            for (i32 i = 0; i < count; i++) {
                if (NuStrICmp(params[i], "throwable") == 0) {
                    process->action_data_1 = 1;
                } else if (NuStrICmp(params[i], "inrange") == 0) {
                    process->action_data_2 = 1;
                } else if (NuStrICmp(params[i], "triggered_by_hit") == 0) {
                    triggered_by_hit = 1;
                } else {
                    char *name = NuStrIStr(params[i], "name");
                    if (name != 0) {
                        name += 5;
                    } else {
                        name = params[i];
                    }
                    if (name != 0 && candidate_count < 16) {
                        GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, force_gizmotype_id, name);
                        if (gizmo != 0 && gizmo->object != 0) {
                            force = (GIZFORCE *)gizmo->object;
                            candidates[candidate_count] = force;
                            if ((force->runtime_flags & 2) && !(force->runtime_flags & 0x10000)) {
                                candidate_count++;
                            }
                        }
                    }
                }
            }
            if (candidate_count != 0) {
                process->action_data_3 = candidates[qrand() / (0xffff / candidate_count + 1)];
            }
        }
    }

    force = (GIZFORCE *)process->action_data_3;
    if (force == 0) {
        return 1;
    }
    if (force->runtime_flags & 1) {
        if (triggered_by_hit != 0) {
            force->runtime_flags |= 0x8000;
        } else {
            packet->movement_look_target = &force->position;
            object->player.pad->runtime_flags |= GAMEPAD_AI_USE_FORCE;
            object->gizforce_target = force;
            if (process->action_data_1 != 0) {
                if (packet->nearest_opponent == 0) {
                    object->player.pad->runtime_flags &= ~GAMEPAD_AI_USE_FORCE;
                    object->gizforce_target = 0;
                }
                return 1;
            }
            if (GizForce_Complete(force) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" i32 Action_TriggerBlowUp(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6) {
    i32 index;
    GIZMOBLOWUP *blowup;
    char *value;
    GIZMO *gizmo;
    blowup = NULL;
    if (param_5 != 0) {
        for (index = 0; index < param_4; ++index) {
            value = NuStrIStr(params[index], "name=");
            if (value != NULL) {
                gizmo = GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, value + 5);
                if (gizmo != NULL) {
                    blowup = (GIZMOBLOWUP *)gizmo->object;
                }
            }
        }
        if (blowup != NULL && (blowup->status_flags & BLOWUP_STATUS_BLOWN_UP) == 0) {
            GizmoBlowupBlowup(blowup, 1, -1, 1, NULL, 1);
        }
    }
    return 1;
}

extern "C" i32 Action_DeflectPlayersPart(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed) {
    i32 index;
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL || !first_time) {
        return 1;
    }
    object = packet->owner->objptr;
    object->flags_ef0 |= APIOBJECT_DEFLECT_PLAYERS_PART;
    if (param_count != 0) {
        for (index = 0; index < param_count; ++index) {
            if (NuStrICmp(params[index], "FALSE") == 0) {
                object->flags_ef0 &= ~APIOBJECT_DEFLECT_PLAYERS_PART;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_SetPathCnxFlag(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                     i32 first_time, f32 param_6) {
    char *from;
    char *to;
    u32 add_flags;
    u32 remove_flags;
    i32 set;
    i32 both_ways;
    i32 index;
    i32 direction;
    both_ways = 0;
    set = 1;
    add_flags = 0;
    remove_flags = 0;
    from = NULL;
    to = NULL;
    if (sys == NULL || sys->path_sys == NULL || sys->path_sys->path_count == 0 || first_time == 0) {
        return 1;
    }

    for (index = 0; index < param_count; ++index) {
        u32 flag;
        char *match = NuStrIStr(params[index], (char *)"from");
        if (match != NULL) {
            from = match + 5;
            continue;
        }
        match = NuStrIStr(params[index], "to");
        if (match != NULL) {
            to = match + 3;
            continue;
        }
        flag = ParseAIPathCnxFlag(params[index]);
        if (flag != 0) {
            add_flags |= flag;
            if (flag == LEGO_AIPATHCNX_JUMP_NOW) {
                remove_flags |= LEGO_AIPATHCNX_DONT_JUMP_NOW;
            } else if (flag == LEGO_AIPATHCNX_DONT_JUMP_NOW) {
                remove_flags |= LEGO_AIPATHCNX_JUMP_NOW;
            } else if (flag == 0x20000000u) {
                both_ways = 1;
            }
            continue;
        }
        if (NuStrICmp(params[index], "bothways") == 0) {
            both_ways = 1;
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            set = 0;
        }
    }

    if (from != NULL && to != NULL) {
        AIPATHCNX *connection = (AIPATHCNX *)AIPAthFindPathCnx(sys, sys->path_sys->active_path, from, to, &direction);
        if (connection != NULL) {
            if (set) {
                connection->traversal_flags[direction] |= add_flags;
                connection->traversal_flags[direction] &= ~remove_flags;
            } else {
                connection->traversal_flags[direction] &= ~add_flags;
            }
            if (both_ways) {
                if (set) {
                    connection->traversal_flags[!direction] |= add_flags;
                    connection->traversal_flags[!direction] &= ~remove_flags;
                } else {
                    connection->traversal_flags[!direction] &= ~add_flags;
                }
            }
        }
    }
    return 1;
}

i32 Action_PlaySfx(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                   f32 delta_time) {
    NUVEC position;
    NUVEC *position_ptr;
    char *name;
    char play_count;
    f32 repeat_delay;
    f32 start_delay;
    i32 index;

    start_delay = 0.0f;
    repeat_delay = 0.0f;
    position_ptr = NULL;
    position.x = 1.0e9f;
    position.y = 1.0e9f;
    position.z = 1.0e9f;
    play_count = 1;
    name = NULL;
    if (first_time == 0) {
        return 1;
    }

    for (index = 0; index < param_count; ++index) {
        char *value;

        value = NuStrIStr(params[index], "name=");
        if (value != NULL) {
            name = value + 5;
            continue;
        }
        value = NuStrIStr(params[index], "playcount=");
        if (value != NULL) {
            play_count = (char)AIParamToFloat(processor, value + 10);
            continue;
        }
        value = NuStrIStr(params[index], "repdelay=");
        if (value != NULL) {
            repeat_delay = AIParamToFloat(processor, value + 9);
            continue;
        }
        value = NuStrIStr(params[index], "startdelay=");
        if (value != NULL) {
            start_delay = AIParamToFloat(processor, value + 11);
            continue;
        }
        value = NuStrIStr(params[index], "x=");
        if (value != NULL) {
            position.x = AIParamToFloat(processor, value + 2);
            continue;
        }
        value = NuStrIStr(params[index], "y=");
        if (value != NULL) {
            position.y = AIParamToFloat(processor, value + 2);
            continue;
        }
        value = NuStrIStr(params[index], "z=");
        if (value != NULL) {
            position.z = AIParamToFloat(processor, value + 2);
            continue;
        }
        value = NuStrIStr(params[index], "character_pos=");
        if (value != NULL) {
            GAMEOBJECT *object;
            object = GetNamedGameObject(sys, value + 14);
            position_ptr = &object->collision_position;
        }
    }

    if (position_ptr == NULL && position.x != 1000000000.0 && position.y != 1000000000.0 && position.z != 1000000000.0) {
        position_ptr = &position;
    }
    if (name != NULL) {
        PlayRepeatSfx(name, -1, start_delay, play_count, repeat_delay, position_ptr);
    }
    return 1;
}

struct AILOCATOR_s {      // size 0x44
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[4];          // 0x40
};

struct GameObject_s {
    u8 pad0[0x5a - 0x0];
    u16 movement_facing_angle;
    u8 pad5c[0x80 - 0x5c];
    nuvec_s v80; // 0x80
    u8 pad8c[0x15b0 - 0x8c];
};

struct Unk_AIPacketObj {
    GameObject_s *obj; // 0x0
    u8 pad4[0x80 - 0x4];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x25c - 0x8c];
};

struct AIPACKET_s {
    u8 pad0[0xa8 - 0x0];

    union {
        char *locator_name;
        struct AILOCATOR_s *locator;
    }; // 0xa8

    u8 padac[0xd0 - 0xac];
    Unk_AIPacketObj *pd0; // 0xd0
    u8 padd4[0x1f0 - 0xd4];
    u32 flags; // 0x1f0
    u8 pad1f4[0x200 - 0x1f4];
};

struct CameraCutMtx_s {
    u8 pad0[0x30];
    nuvec_s translation; // 0x30
};

// from lb1 legogame/aiactions_unk.cpp
// The game measures "spline_dist_offset=" with the length of
// "attach_to_spline=", so its value starts two characters early.

i32 Action_EndCameraCut(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed) {
    char *value;
    i32 i;

    if (first_time != 0 && MiniCutCam != 0) {
        for (i = 0; i < param_count; ++i) {
            value = NuStrIStr(params[i], "end_time=");
            if (value != NULL) {
                ObstacleCamEnd = AIParamToFloat(processor, value + 9);
                ObstacleCamEnd += ObstacleCamTime;
            } else {
                value = NuStrIStr(params[i], "blend_out_time=");
                if (value != NULL) {
                    ObstacleCamBlendOutTime = AIParamToFloat(processor, value + 15);
                }
            }
        }
    }
    return 1;
}

extern "C" i32 Action_DontRaycastLOS(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                     f32 param_6) {
    i32 index;
    if (param_5 != 0 && WORLD->object_sys != NULL) {
        WORLD->object_sys->flags_word |= 1u;
        for (index = 0; index < param_4; ++index) {
            if (NuStrICmp(params[index], (char *)AIScriptFalse) == 0) {
                WORLD->object_sys->flags_word &= ~1u;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_SetForceBack(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6) {
    i32 index;
    APIOBJECT *lookup;
    GAMEOBJECT *object;
    NUVEC *position;
    f32 radius;
    i32 type;
    i32 enabled;
    char *value;
    AILOCATOR *locator;

    radius = 1.5f;
    object = NULL;
    enabled = 1;
    type = 0;
    position = NULL;
    if (param_5 == 0) {
        return 1;
    }

    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    for (index = 0; index < param_4; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            {
                lookup = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(sys, value + 10) : NULL;
                object = lookup != NULL ? lookup->owner : NULL;
            }
        } else if ((value = NuStrIStr(params[index], "locator=")) != NULL) {
            locator = AIPathFindLocator(sys, value + 8);
            if (locator != NULL) {
                position = &locator->position;
            }
        } else if ((value = NuStrIStr(params[index], "radius=")) != NULL) {
            radius = AIParamToFloat(processor, value + 7);
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            enabled = 0;
        } else if (NuStrICmp(params[index], "type=CHOKE") == 0) {
            type = 1;
        } else if (NuStrICmp(params[index], "type=DROID") == 0) {
            type = 2;
        } else if (NuStrICmp(params[index], "type=ComboOpponent") == 0) {
            type = 3;
        }
    }

    if (enabled != 0) {
        if (object != NULL || position != NULL) {
            SetForceBack(object, position, radius, type);
        }
    } else {
        ResetForceBack();
    }
    return 1;
}
