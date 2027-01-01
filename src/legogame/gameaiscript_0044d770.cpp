// legogame/gameaiscript_0044d770.cpp: ported from saga-pc (tools/mapping/port.py).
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

extern "C" f32 Condition_GizmoOutput3(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (argument != NULL) {
        return (f32)(u32)GizmoGetOutput(WORLD->gizmo_sys, argument, 3, 1);
    }
    return 0.0f;
}

extern "C" void *Condition_GizmoVisibilityInit(AISYS *system, char *name, AISCRIPT *script) {
    return name != NULL ? GizmoFindByName(WORLD->gizmo_sys, -1, name) : NULL;
}

extern "C" f32 Condition_GizmoVisibility(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (argument != NULL) {
        return (f32)GizmoGetVisibility(WORLD->gizmo_sys, argument);
    }
    return 0.0f;
}

extern "C" void *Condition_FlowBoxCompleteInit(AISYS *system, char *name, AISCRIPT *script) {
    return name != NULL ? FlowBoxFindByName(WORLD->giz_flow, name) : NULL;
}

extern "C" f32 Condition_FlowBoxComplete(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    FLOWBOX *box = (FLOWBOX *)argument;
    if (box != NULL) {
        return box->finished ? 1.0 : 0.0;
    }
    return 0.0f;
}

extern "C" void *Condition_AngleAboutMyLocatorToPlayerInit(AISYS *unused0, char *name, AISCRIPT *unused2) {
    return (void *)(name != NULL && NuStrICmp(name, "player1") == 0 ? 1 : -1);
}

extern "C" f32 Condition_AngleAboutMyLocatorToPlayer(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *packet, char *unused3,
                                                     void *argument) {
    if (argument != NULL && processor->locator != NULL && packet != NULL && packet->owner != NULL) {
        GAMEOBJECT *target = NULL;
        if ((intptr_t)argument == -1) {
            target = player;
        } else if ((intptr_t)argument == 1) {
            target = Player[1];
        }
        if (target != NULL) {
            NUANG object_angle = NuAtan2D(packet->owner->position.x - processor->locator->position.x,
                                          packet->owner->position.z - processor->locator->position.z);
            NUANG target_angle =
                NuAtan2D(target->position.x - processor->locator->position.x, target->position.z - processor->locator->position.z);
            return (f32)(NuAngSub(target_angle, object_angle));
        }
    }
    return 0.0f;
}

extern "C" f32 Condition_AnimSpeedMul(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        return packet->owner->objptr->animation_speed_multiplier;
    }
    return 1.0f;
}

extern "C" void *Condition_PickupBeenTurnedOnInit(AISYS *system, char *name, AISCRIPT *script) {
    if (name != NULL) {
        return GizmoPickup_FindByName(WORLD, name);
    }
    return NULL;
}

extern "C" f32 Condition_PickupBeenTurnedOn(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (argument != NULL) {
        return (f32)GizmoPickup_BeenTurnedOn((GIZMOPICKUP *)argument);
    }
    return 0.0f;
}
