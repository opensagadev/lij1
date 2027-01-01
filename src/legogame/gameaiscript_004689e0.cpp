// legogame/gameaiscript_004689e0.cpp: ported from saga-pc (tools/mapping/port.py).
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
extern "C" i32 Action_IgnoreTriggerSet(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    u32 mask = 0;
    if (flags == 0) {
        return 1;
    }
    if (packet != 0 && packet->owner != 0) {
        obj = packet->owner->objptr;
    }
    for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0) {
            obj = GetNamedGameObjectInl(sys, s + 10);
        } else if ((s = NuStrIStr(args[i], "set=")) != 0) {
            i32 set = (i32)AIParamToFloat(process, s + 4);
            if ((u32)(set - 1) <= 30) {
                mask |= 1 << (set - 1);
            }
        }
    }
    if (obj != 0) {
        obj->ignored_trigger_sets |= mask;
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanCollideWithObjects(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                            f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->flags_ef4 &= ~0x80000;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "TRUE") == 0) {
                object->flags_ef4 |= 0x80000;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_AddTorpedoPacket(AISYS *unused0, AISCRIPTPROCESS *unused1, AIPACKET *packet, char **params, i32 param_count,
                                       i32 first_time, f32 unused6) {
    GAMEOBJECT *object = NULL;
    i32 count = 0;
    u8 flags = 0;
    i32 index;
    char *value;
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    if (first_time != 0) {
        for (index = 0; index < param_count; ++index) {
            value = NuStrIStr(params[index], "torpedo");
            if (value != NULL) {
                count = (i32)AIParamToFloat(&packet->script_processor, value + 8);
                if (count < 0) {
                    count = 0;
                } else if (count > getMaxTorpedos(NULL)) {
                    count = getMaxTorpedos(NULL);
                }
            } else if (NuStrICmp(params[index], "CANBESTOLEN") == 0) {
                flags |= 0x20;
            }
        }
    }
    if (object != NULL) {
        if (object->player.torpedo != NULL) {
            FreeTorpedoPacket(&object->player.torpedo);
        }
        object->player.torpedo = GetTorpedoPacket();
        if (object->player.torpedo != NULL && count != 0) {
            object->player.torpedo->count = (u8)count;
            object->player.torpedo->flags |= flags;
            for (index = 0; index < count; ++index) {
                object->player.torpedo->pickup_positions[index] = object->collision_position;
                object->player.torpedo->pickup_timer = 0.8f;
                object->player.torpedo->pickup_state = 0;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetShootOpponents(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                        f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    if (flags != 0) {
        object->portal_flags |= APIOBJECT_SHOOT_OPPONENTS;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "false") == 0) {
                object->portal_flags &= ~APIOBJECT_SHOOT_OPPONENTS;
            }
        }
    }
    return 1;
}
