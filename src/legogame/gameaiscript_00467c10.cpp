// legogame/gameaiscript_00467c10.cpp: ported from saga-pc (tools/mapping/port.py).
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

static GAMEOBJECT *GetNamedGameObject(void *sys, char *name) {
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

extern "C" i32 Action_SetTechnoComplete(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                        i32 first_time, f32 elapsed) {
    i32 complete = 1;
    GAMEOBJECT *object = NULL;
    TECHNO *techno = NULL;
    i32 index;
    char *value;
    if (packet != NULL && packet->owner != NULL) {
        object = packet->owner->objptr;
    }
    if (first_time) {
        for (index = 0; index < count; ++index) {
            value = NuStrIStr(params[index], "techno");
            if (value != NULL) {
                GIZMO *gizmo;
                value += NuStrLen("techno") + 1;
                gizmo = GizmoFindByName(WORLD->gizmo_sys, GizmoGetTypeIDByName(WORLD->gizmo_sys, "Techno"), value);
                if (gizmo != NULL && gizmo->object != NULL) {
                    techno = (TECHNO *)gizmo->object;
                }
            } else if (NuStrICmp(params[index], "FALSE") == 0) {
                complete = 0;
            } else if ((value = NuStrIStr(params[index], "controlling")) != NULL) {
                value += NuStrLen("controlling") + 1;
                object = GetNamedGameObject(WORLD->ai_sys, value);
            }
        }
        if (object != NULL) {
            techno = Technos_FindControllingTechno(object);
        }
        if (techno != NULL) {
            techno->complete = complete;
        }
    }
    return 1;
}

extern "C" i32 Action_LetGoOfBalloon(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 elapsed) {
    if (packet != NULL && packet->owner != NULL) {
        LetGoOfBalloon(packet->owner->objptr);
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_DrawBossHitPoints(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                        f32 time) {
    GAMEOBJECT *obj = 0;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp(args[i], "reset") == 0) {
                obj = 0;
            }
        }
        DrawBossHitPoints(obj);
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CompleteLevel(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    char *cutscene = 0;
    LEVELDATA *level = 0;
    LEVELDATA *freeplay_level = 0;
    if (flags != 0) {
        for (i32 index = 0; index < argc; ++index) {
            char *value = NuStrIStr(args[index], "cutscene=");
            if (value != 0) {
                cutscene = value + NuStrLen("cutscene=");
            } else if ((value = NuStrIStr(args[index], "newlevel=")) != 0) {
                value += NuStrLen("newlevel=");
                level = Level_FindByName(value, 0);
            } else if ((value = NuStrIStr(args[index], "freeplay_level=")) != 0) {
                value += NuStrLen("freeplay_level=");
                freeplay_level = Level_FindByName(value, 0);
            }
        }
        if (FreePlay == 0 && cutscene != 0 &&
            ((void *(*)(void *, void *, char *, i32))NewCutScene)(0, WORLD->cutscene_sys, cutscene, 0) != 0) {
            return 1;
        }
        if (FreePlay != 0) {
            if (freeplay_level != 0) {
                GoToNewLevel(freeplay_level->index);
                return 1;
            }
            if (level != 0 && (level->flags & 0xe0) != 0) {
                level = Area_FindStatusLevel(WORLD->area, 0);
            }
        }
        if (level != 0) {
            GoToNewLevel(level->index);
        } else {
            CompleteLevel(WORLD);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_GoToNewLevel(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    LEVELDATA *level = 0;
    LEVELDATA *freeplay_level = 0;
    char *cutscene = 0;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "freeplay_level=");
            if (s != 0) {
                if (FreePlay != 0) {
                    s += NuStrLen("freeplay_level=");
                    freeplay_level = Level_FindByName(s, 0);
                }
            } else if ((s = NuStrIStr(args[i], "level=")) != 0) {
                s += NuStrLen("level=");
                level = Level_FindByName(s, 0);
            } else if ((s = NuStrIStr(args[i], "cutscene=")) != 0) {
                cutscene = s + NuStrLen("cutscene=");
            }
        }
    }
    if (FreePlay == 0 && cutscene != 0 && ((void *(*)(void *, void *, char *, i32))NewCutScene)(0, WORLD->cutscene_sys, cutscene, 0) != 0) {
        return 1;
    }
    if (freeplay_level != 0) {
        GoToNewLevel(freeplay_level->index);
        return 1;
    }
    if (level != 0) {
        GoToNewLevel(level->index);
    }
    return 1;
}
