// legogame/gameaiscript_00465680.cpp: ported from saga-pc (tools/mapping/port.py).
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
i32 turret_gizmotype_id = -1;

struct AISYS_s;

struct AISYS_s;

i32 Action_AlertCreatures(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                          f32 delta) {
    GAMEOBJECT *object;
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
    for (index = 0; index < count; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            found = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 10) : NULL;
            object = found != NULL ? found->owner : NULL;
        }
    }
    if (object != NULL) {
        AlertSurroundingCreatures(object, &object->collision_position);
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetLastAttacker(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *attacker = NULL;
    GAMEOBJECT *victim = NULL;
    i32 i = 0;
    if (flags != 0) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            victim = packet->owner->objptr;
        }
        for (; i < argc; i++) {
            char *value = NuStrIStr(args[i], "victim=");
            if (value != NULL) {
                victim = GetNamedGameObjectInl(sys, value + 7);
            } else if (NuStrICmp(args[i], "attacker=opponent") == 0) {
                if (packet != NULL && packet->opponent != NULL) {
                    attacker = packet->opponent->owner;
                }
            } else if ((value = NuStrIStr(args[i], "attacker=")) != NULL) {
                attacker = GetNamedGameObjectInl(sys, value + 9);
            } else if (NuStrICmp(args[i], "attacker=player") == 0) {
                attacker = sys->player_1->owner;
            }
        }
        if (victim != NULL && attacker != NULL) {
            victim->last_attacker = attacker;
        }
    }
    return 1;
}

extern "C" i32 Action_LinkTurretToController(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                             i32 first_time, f32 elapsed) {
    i32 index;
    APIOBJECT *lookup;
    GIZTURRET_s *turret;
    GAMEOBJECT *controller;
    char *value;
    GIZMO *gizmo;

    turret = NULL;
    controller = NULL;
    if (first_time == 0) {
        return 1;
    }
    for (index = 0; index < param_count; ++index) {
        value = NuStrIStr(params[index], "turret=");
        if (value != NULL) {
            gizmo = GizmoFindByName(WORLD->gizmo_sys, turret_gizmotype_id, value + 7);
            if (gizmo != NULL && gizmo->object != NULL) {
                turret = (GIZTURRET_s *)gizmo->object;
            }
        } else if ((value = NuStrIStr(params[index], "controller=")) != NULL) {
            {
                lookup = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 11) : NULL;
                controller = lookup != NULL ? lookup->owner : NULL;
            }
        }
    }
    if (turret != NULL) {
        turret->controller = controller;
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_TakeOver(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    i32 release = 0;
    GAMEOBJECT *obj = NULL;
    GAMEOBJECT *target = NULL;
    if (flags == 0) {
        return 1;
    }
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        obj = packet->owner->objptr;
        target = obj->takeover_target;
    }
    for (i32 i = 0; i < argc; i++) {
        char *value = NuStrIStr(args[i], "character=");
        if (value != NULL) {
            obj = GetNamedGameObjectInl(sys, value + 10);
        } else if ((value = NuStrIStr(args[i], "player=")) != NULL) {
            i32 n = (i32)AIParamToFloat(process, value + 7) - 1;
            if ((u32)n <= 1) {
                obj = Player[n];
            }
        } else if ((value = NuStrIStr(args[i], "target=")) != NULL) {
            target = GetNamedGameObjectInl(sys, value + 7);
        } else if (NuStrIStr(args[i], "last") != NULL) {
            target = obj->player.takeover_owner;
        } else if (NuStrIStr(args[i], "Opponent") != NULL) {
            if (packet->opponent != NULL) {
                target = packet->opponent->owner;
            }
        } else if (NuStrIStr(args[i], "release") != NULL) {
            release = 1;
        }
    }
    if (obj != NULL) {
        if (target != NULL && !release) {
            if ((target->character_data->model_flags & 0x40000000) &&
                (target->player.character_context == 0x17 || target->player.character_context == 0x3e)) {
                return 0;
            }
            if (target->player.takeover_source == NULL && (target->character_data->game_character->flags_090 & 0x40) &&
                !(obj->character_data->model_flags & 0x10)) {
                if (!(target->flags_1fc_word & 0x1000)) {
                    return 0;
                }
                TakeOverGameObject(obj, target, 1, 0);
                return 1;
            }
        } else if (release) {
            ReleaseTakeOver(obj, 0);
        }
    }
    return 1;
}

extern "C" i32 Action_ReleaseTakeOver(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6) {
    i32 index;
    APIOBJECT *lookup;
    GAMEOBJECT *object;
    char *value;

    object = NULL;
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
        }
    }
    if (object != NULL && object->player.takeover_source != NULL) {
        ReleaseTakeOver(object, 0);
    }
    return 1;
}

i32 Action_RegisterTakeOverObject(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                  f32 delta) {
    GAMEOBJECT *object;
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
    for (index = 0; index < count; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            found = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 10) : NULL;
            object = found != NULL ? found->owner : NULL;
        }
    }
    if (object != NULL) {
        RegisterTakeOverObject(object);
    }
    return 1;
}

extern "C" i32 Action_AddGameMsgCount(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                      i32 first_time, f32 unused6) {
    GAMEOBJECT *object;
    NUVEC *position;
    i32 count = 0;
    i32 total = 0;
    u8 red = 0;
    u8 green = 0;
    u8 blue = 0;
    i32 index;
    char *value;
    GIZAIMESSAGE *message;
    position = NULL;
    object = NULL;
    if (first_time != 0) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            object = packet->owner->objptr;
        }
        for (index = 0; index < param_count; ++index) {
            if (NuStrICmp("mypos", params[index]) == 0 && object != NULL) {
                position = &object->collision_position;
            } else if ((value = NuStrIStr(params[index], "total=")) != NULL) {
                total = (i32)AIParamToFloat(processor, value + 6);
            } else if ((value = NuStrIStr(params[index], "count=")) != NULL) {
                count = (i32)AIParamToFloat(processor, value + 6);
            } else if ((value = NuStrIStr(params[index], "messageval=")) != NULL) {
                message = CheckGizAIMessage(gizaimessagesys, value + 11, NULL);
                if (message != NULL) {
                    count = (i32)message->value;
                }
            } else if ((value = NuStrIStr(params[index], "Red=")) != NULL) {
                red = (u8)AIParamToFloat(processor, value + 4);
            } else if ((value = NuStrIStr(params[index], "Green=")) != NULL) {
                green = (u8)AIParamToFloat(processor, value + 6);
            } else if ((value = NuStrIStr(params[index], "Blue=")) != NULL) {
                blue = (u8)AIParamToFloat(processor, value + 5);
            }
        }
        if (count != 0 && count <= total) {
            AddGameMsgCount(position, count, total, red, green, blue, 0.75f);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanBeCarried(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = NULL;
    i32 enabled = 1;
    if (flags != 0) {
        if (packet != NULL && packet->owner != NULL) {
            obj = packet->owner->objptr;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                if (NuStrICmp(args[i], "FALSE") == 0) {
                    enabled = 0;
                } else {
                    char *value = NuStrIStr(args[i], "character=");
                    if (value != NULL) {
                        obj = GetNamedGameObjectInl(sys, value + 10);
                    }
                }
            }
        }
        if (obj != NULL) {
            if (obj->player.character_context == 0x3c || obj->player.takeover_source != NULL) {
                Player_ClearContext(obj, 1);
            }
            obj->can_be_carried = enabled;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanBeTargettedByCable(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                            f32 time) {
    GAMEOBJECT *obj = NULL;
    i32 enabled = 1;
    if (flags != 0) {
        if (packet != NULL && packet->owner != NULL) {
            obj = packet->owner->objptr;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                if (NuStrICmp(args[i], "FALSE") == 0) {
                    enabled = 0;
                } else {
                    char *value = NuStrIStr(args[i], "character=");
                    if (value != NULL) {
                        obj = GetNamedGameObjectInl(sys, value + 10);
                    }
                }
            }
        }
        if (obj != NULL) {
            obj->can_be_targetted_by_cable = enabled;
        }
    }
    return 1;
}

extern "C" i32 Action_IgnoreLastSafePathPos(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                            i32 first_time, f32 elapsed) {
    GAMEOBJECT *object = NULL;
    APIOBJECT *named;
    i32 enabled = 1;
    i32 index;
    char *value;
    if (first_time != 0) {
        if (packet != NULL && packet->owner != NULL) {
            object = packet->owner->objptr;
        }
        if (count != 0) {
            for (index = 0; index < count; ++index) {
                if (NuStrICmp(params[index], "FALSE") == 0) {
                    enabled = 0;
                } else {
                    value = NuStrIStr(params[index], "character=");
                    if (value != NULL) {
                        if (GetNamedGameObjectCallback != NULL) {
                            named = GetNamedGameObjectCallback(system, value + 10);
                            object = named != NULL ? named->owner : NULL;
                        } else {
                            object = NULL;
                        }
                    }
                }
            }
        }
        if (object != NULL) {
            if (object->player.character_context == CHARACTER_CONTEXT_GET_IN || object->player.rider != NULL) {
                Player_ClearContext(object, 1);
            }
            object->flags_ef4 = (object->flags_ef4 & ~0x1000000) | ((enabled & 1) << 24);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_AwkwardShapeOverride(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                           f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0) {
            obj = packet->owner->objptr;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                if (NuStrICmp(args[i], "FALSE") == 0) {
                    on = 0;
                } else {
                    char *s = NuStrIStr(args[i], "character=");
                    if (s != 0) {
                        obj = GetNamedGameObjectInl(sys, s + 10);
                    }
                }
            }
        }
        if (obj != 0) {
            if (obj->player.character_context == 0x3c || obj->player.takeover_source != 0) {
                Player_ClearContext(obj, 1);
            }
            obj->awkward_shape_override = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_IgnoreSlideTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                         f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0) {
            obj = packet->owner->objptr;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                if (NuStrICmp(args[i], "FALSE") == 0) {
                    on = 0;
                } else {
                    char *s = NuStrIStr(args[i], "character=");
                    if (s != 0) {
                        obj = GetNamedGameObjectInl(sys, s + 10);
                    }
                }
            }
        }
        if (obj != 0) {
            obj->ignore_slide_terrain = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SplineFollowTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                          f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0) {
            obj = packet->owner->objptr;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                if (NuStrICmp(args[i], "FALSE") == 0) {
                    on = 0;
                } else {
                    char *s = NuStrIStr(args[i], "character=");
                    if (s != 0) {
                        obj = GetNamedGameObjectInl(sys, s + 10);
                    }
                }
            }
        }
        if (obj != 0) {
            obj->spline_follow_terrain = on;
        }
    }
    return 1;
}
