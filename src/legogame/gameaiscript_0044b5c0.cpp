// legogame/gameaiscript_0044b5c0.cpp: ported from saga-pc (tools/mapping/port.py).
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

extern "C" f32 Condition_NumBaddies(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    i32 count = 0;
    i32 index;
    GAMEOBJECT *object = Obj;
    for (index = 0; index < HIGHGAMEOBJECT; index++, object++) {
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) && (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) &&
            (object->flags_1f8 & APIOBJECT_SIDE_BADDIE)) {
            count++;
        }
    }
    return (f32)count;
}

extern "C" void *Condition_NumForceObjectsInit(AISYS *system, char *name, AISCRIPT *unused2) {
    i32 flags = 0;
    if (name != NULL && system != NULL) {
        if (NuStrIStr(name, "throwable") != NULL) {
            flags = 1;
        }
        if (NuStrIStr(name, "inrange") != NULL) {
            flags |= 2;
        }
    }
    return (void *)flags;
}

/* The count was never written: only the packet guard is left, and every path returns zero. */
extern "C" f32 Condition_NumForceObjects(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (packet == NULL || packet->owner == NULL) {
        return 0.0f;
    }
    return 0.0f;
}

extern "C" void *Condition_BeenToLevelInit(AISYS *system, char *name, AISCRIPT *script) {
    i32 index;
    if (name != NULL && system != NULL && WORLD->area != NULL) {
        for (index = 0; index < WORLD->area->level_count; ++index) {
            if (NuStrICmp(name, LDataList[WORLD->area->levels[index]].name) == 0) {
                return (void *)index;
            }
        }
    }
    return (void *)-1;
}

extern "C" f32 Condition_BeenToLevel(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    i32 index = (i32)argument;
    if (index != -1) {
        return (f32)(LevelProgressData[index].flags & 1u);
    }
    return 0.0f;
}

extern "C" void *Condition_LastLevelInit(AISYS *system, char *name, AISCRIPT *unused2) {
    if (name != NULL && system != NULL && WORLD->area != NULL) {
        i32 index;
        for (index = 0; index < LEVELCOUNT; ++index) {
            if (NuStrICmp(name, LDataList[index].name) == 0) {
                return (void *)index;
            }
        }
    }
    return (void *)(-1);
}

extern "C" f32 Condition_LastLevel(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (LastLData != NULL && LastLData->index == (i32)argument) {
        return 1.0f;
    }
    return 0.0f;
}

extern "C" void *Condition_MessageInit(AISYS *system, char *name, AISCRIPT *script) {
    void *message = NULL;
    if (name != NULL && system != NULL && gizaimessagesys != NULL) {
        message = CheckGizAIMessage(gizaimessagesys, name, NULL);
    }
    return message;
}

extern "C" f32 Condition_Message(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    GIZAIMESSAGE *message = (GIZAIMESSAGE *)argument;
    if (message != NULL) {
        return message->value;
    }
    return 0.0f;
}

struct AISYS_s;

struct AISYS_s;
