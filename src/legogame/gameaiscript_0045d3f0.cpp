// legogame/gameaiscript_0045d3f0.cpp: ported from saga-pc (tools/mapping/port.py).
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

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_ContextSetAnimation(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                          f32 time) {
    i32 ncycles = 0;
    i16 anim = -1;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    GAMEOBJECT *obj = packet->owner->objptr;
    if (flags != 0) {
        if (argc > 0) {
            anim = ActionFromName(args[0]);
        }
        if (argc > 1) {
            ncycles = (i32)AIParamToFloat(process, args[1]);
        }
        if (anim != -1) {
            ResetAnimPacket(&obj->anim_packet, anim);
            obj->player.character_context = 0x73;
            obj->player.context_animation = anim;
            if (ncycles != 0) {
                obj->player.context_timer = AnimDuration(obj->id, anim, 0.0f, 0.0f, 1) * ncycles;
            } else {
                obj->player.context_timer = AnimDuration(obj->id, anim, 0.0f, 0.0f, 1);
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_AIScriptAnimContextReset(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                               f32 time) {
    if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
        GAMEOBJECT *object = packet->owner->objptr;
        if (object != 0) {
            object->player.character_context = 0x73;
        }
    }
    return 1;
}

i32 Action_AnimTimeRandom(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                          f32 delta) {
    GAMEOBJECT *object;
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
        SetAnimTimeRandom(object->character_model, &object->anim_packet);
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_AlwaysTriggerObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                            f32 time) {
    i32 on = 1;
    GIZOBSTACLE *obstacle = 0;
    if (flags != 0) {
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "name=");
                if (s != 0) {
                    GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, obstacle_gizmotype_id, s + 5);
                    if (gizmo != 0) {
                        obstacle = (GIZOBSTACLE *)gizmo->object;
                    }
                } else if (NuStrICmp(args[i], "FALSE") == 0) {
                    on = 0;
                }
            }
            if (obstacle != 0) {
                obstacle->runtime_bits.locked_open = on;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanTriggerObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                         f32 time) {
    i32 blocked = 0;
    GIZOBSTACLE *obstacle = 0;
    if (flags != 0) {
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "name=");
                if (s != 0) {
                    GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, obstacle_gizmotype_id, s + 5);
                    if (gizmo != 0) {
                        obstacle = (GIZOBSTACLE *)gizmo->object;
                    }
                } else if (NuStrICmp(args[i], "FALSE") == 0) {
                    blocked = 1;
                }
            }
            if (obstacle != 0) {
                obstacle->runtime_bits.locked_shut = blocked;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_StopObstacleLooping(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                          f32 time) {
    GIZOBSTACLE *obstacle = 0;
    i32 on = 1;
    if (flags != 0 && argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, obstacle_gizmotype_id, s + 5);
                if (gizmo != 0) {
                    obstacle = (GIZOBSTACLE *)gizmo->object;
                }
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                on = 0;
            }
        }
        if (obstacle != 0) {
            GizObstacle_StopLooping(obstacle, on);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_PlayGizObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    i32 stay_shut = 0;
    GIZOBSTACLE *obstacle = 0;
    i32 backwards = 0;
    i32 stay_open = 0;
    i32 snap = 0;
    if (flags != 0 && argc != 0) {
        for (i32 index = 0; index < argc; ++index) {
            char *value = NuStrIStr(args[index], "name=");
            if (value != 0) {
                GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, obstacle_gizmotype_id, value + 5);
                if (gizmo != 0) {
                    obstacle = (GIZOBSTACLE *)gizmo->object;
                }
            } else if (NuStrICmp(args[index], "backwards") == 0) {
                backwards = 1;
            } else if (NuStrICmp(args[index], "stayopen") == 0) {
                stay_open = 1;
            } else if (NuStrICmp(args[index], "stayshut") == 0) {
                stay_shut = 1;
            } else if (NuStrICmp(args[index], "SNAP") == 0) {
                snap = 1;
            }
        }

        if (obstacle != 0) {
            if (backwards || stay_shut) {
                if (snap) {
                    GizObstacle_JumpToStart(obstacle);
                } else {
                    GizObstacle_PlayBackwards(obstacle);
                }
            } else if (snap) {
                GizObstacle_JumpToEnd(obstacle);
            } else {
                GizObstacle_PlayForwards(obstacle);
            }
            obstacle->runtime_bits.locked_open = stay_open;
            obstacle->runtime_bits.locked_shut = stay_shut;
        }
    }
    return 1;
}

i32 Action_PlayGizSpecial(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5, f32 param_6) {
    i32 index;
    GIZSPECIAL_s *special;
    i32 backwards;
    i32 snap;
    i32 restart;
    char *value;
    GIZMO *gizmo;

    special = NULL;
    backwards = 0;
    snap = 0;
    restart = 0;
    if (param_5 != 0 && param_4 != 0) {
        for (index = 0; index < param_4; ++index) {
            value = NuStrIStr(params[index], "name=");
            if (value != NULL) {
                gizmo = GizmoFindByName(WORLD->gizmo_sys, gizspecial_gizmotype_id, value + 5);
                if (gizmo != NULL) {
                    special = (GIZSPECIAL_s *)gizmo->object;
                }
            } else if (NuStrICmp(params[index], "backwards") == 0) {
                backwards = 1;
            } else if (NuStrICmp(params[index], "SNAP") == 0) {
                snap = 1;
            } else if (NuStrICmp(params[index], "Restart") == 0) {
                restart = 1;
            }
        }

        if (special != NULL) {
            if (backwards != 0) {
                if (snap != 0) {
                    GameAnimSet_JumpToStart(special->anim_set);
                } else {
                    if (restart != 0) {
                        GameAnimSet_JumpToEnd(special->anim_set);
                    }
                    GameAnimSet_Play(special->anim_set, -1.0f, 1);
                }
            } else if (snap != 0) {
                GameAnimSet_JumpToEnd(special->anim_set);
            } else {
                if (restart != 0) {
                    GameAnimSet_JumpToStart(special->anim_set);
                }
                GameAnimSet_Play(special->anim_set, 1.0f, 1);
            }
        }
    }
    return 1;
}

extern "C" i32 Action_SetObstacleToEnd(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                       f32 param_6) {
    GIZOBSTACLE *obstacle = NULL;
    if (param_5 != 0 && param_4 != 0) {
        i32 index;
        for (index = 0; index < param_4; ++index) {
            char *value = NuStrIStr(params[index], "name=");
            if (value != NULL) {
                obstacle = GizObstacle_FindByName(WORLD->giz_obstacle_sys, value + 5);
            }
        }
        if (obstacle != NULL) {
            GizObstacle_JumpToEnd(obstacle);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanOpenDoors(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *obj = packet->owner->objptr;
    if (flags != 0) {
        obj->flags_1044 |= 1;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "TRUE") == 0) {
                obj->flags_1044 |= 1;
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                obj->flags_1044 &= ~1;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_CanShootOffScreen(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                        i32 first_time, f32 elapsed) {
    i32 index;
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    if (first_time != 0) {
        object->flags_1044 |= 4u;
        for (index = 0; index < param_count; ++index) {
            if (NuStrICmp(params[index], "TRUE") == 0) {
                object->flags_1044 |= 4u;
            } else if (NuStrICmp(params[index], "FALSE") == 0) {
                object->flags_1044 &= ~4u;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_KeepWeaponOut(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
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
            obj->keep_weapon_out = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SnapWeaponOut(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 keep_out = -1;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0) {
            obj = packet->owner->objptr;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "character=");
                if (s != 0) {
                    obj = GetNamedGameObjectInl(sys, s + 10);
                } else if ((s = NuStrIStr(args[i], "keep_out=")) != 0) {
                    keep_out = NuStrICmp(s + 9, "TRUE") == 0;
                } else if (NuStrICmp(args[i], "FALSE") == 0) {
                    on = 0;
                }
            }
        }
        if (obj != 0) {
            if (on != 0) {
                obj->player.flags_e20 |= APIOBJECT_WEAPON_OUT;
                obj->player.weapon_scale = 1.0f;
                if (keep_out != -1) {
                    obj->keep_weapon_out = keep_out;
                }
            } else {
                obj->player.weapon_scale = 0.0f;
                obj->player.flags_e20 &= ~APIOBJECT_WEAPON_OUT;
                obj->keep_weapon_out = 0;
            }
        }
    }
    return 1;
}
