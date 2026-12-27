// legogame/gizactions.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/ai/aisys/gameaiscript.h"
#include "legoapi/audio/radio.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/gizmos/traps/gizturrets.h"
#include "legoapi/gizmos/trigger/gizspecial.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/particles.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuvec.h"
#include "legoapi/ai/core/aisysall.h"
#include "legoapi/ai/game/creature.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" i32 obstacle_gizmotype_id;

extern "C" void GizActions_SetVisibility(GIZFLOW *unused0, FLOWBOX *unused1, char **params, i32 count) {
    i32 i;
    nuhspecial_s special;
    i32 visible = 1;
    memset(&special, 0, sizeof(special));
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            NuSpecialFind(WORLD->current_gscn, &special, value + 5, 1);
        } else if (NuStrIStr(params[i], "FALSE") != NULL) {
            visible = 0;
        }
    }
    if (NuSpecialExistsFn(&special) != 0) {
        NuSpecialSetVisibility(&special, visible);
    }
}

extern "C" void GizActions_SetPickupVisibility(GIZFLOW *flow, FLOWBOX *box, char **params, i32 count) {
    i32 i;
    i32 id = -1;
    i32 visible = 1;
    GIZMOPICKUP *pickup = NULL;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            value += NuStrLen("name=");
            pickup = GizmoPickup_FindByName(WORLD, value);
        } else if ((value = NuStrIStr(params[i], "id=")) != NULL) {
            value += NuStrLen("id") + 1;
            id = NuAToI(value);
        } else if (NuStrIStr(params[i], "FALSE") != NULL) {
            visible = 0;
        }
    }
    if (pickup != NULL) {
        pickup->state_enabled = visible;
        pickup->state_visible = visible;
        pickup->state_activated = visible;
        return;
    }
    if (id < 0) {
        return;
    }
    pickup = WORLD->pickup_runtime_sys->pickups;
    for (i = 0; pickup != NULL && i < WORLD->pickup_runtime_sys->pickup_count; ++i, ++pickup) {
        if (pickup->state_collected == 0 && pickup->activation_group == id) {
            pickup->state_enabled = visible;
            pickup->state_visible = visible;
            pickup->state_activated = visible;
        }
    }
}

extern "C" void GizActions_ChangeObstTriggerType(GIZFLOW *flow, FLOWBOX *unused1, char **params, int count) {
    i32 index;
    struct gizmo_s *gizmo;
    i32 mode = -1;
    char *name = NULL;
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "name=");
        if (value != NULL) {
            name = value + NuStrLen("name=");
        } else if (NuStrICmp(params[index], "AUTOSTART") == 0) {
            mode = OBSTACLE_TRIGGER_AUTOSTART;
        } else if (NuStrICmp(params[index], "PROXIMITY") == 0) {
            mode = OBSTACLE_TRIGGER_PROXIMITY;
        } else if (NuStrICmp(params[index], "PROXIMITYGROUND") == 0) {
            mode = OBSTACLE_TRIGGER_PROXIMITY_GROUND;
        } else if (NuStrICmp(params[index], "NOTRIGGER") == 0) {
            mode = OBSTACLE_TRIGGER_NONE;
        } else if (NuStrICmp(params[index], "TECHNOONLY") == 0) {
            mode = OBSTACLE_TRIGGER_TECHNO_ONLY;
        } else if (NuStrICmp(params[index], "INBOXANDGROUND") == 0) {
            mode = OBSTACLE_TRIGGER_IN_BOX_AND_GROUND;
        } else if (NuStrICmp(params[index], "INBOX") == 0) {
            mode = OBSTACLE_TRIGGER_IN_BOX;
        } else if (NuStrICmp(params[index], "PUSHONLY") == 0) {
            mode = OBSTACLE_TRIGGER_PUSH_ONLY;
        }
    }
    if (name == NULL || mode == -1) {
        return;
    }
    gizmo = GizmoFindByName((GIZMOSYS *)flow->gizmo_sys, obstacle_gizmotype_id, name);
    if (gizmo != NULL && gizmo->object != NULL) {
        gizmo->obstacle->mode = (u8)(mode);
    }
}

extern "C" void GizAction_SetAIMessage(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    i32 index;
    struct gizaimessage_s *message;
    f32 value = 0.0f;
    i32 mode = 0;
    char *name = NULL;
    for (index = 0; index < count; ++index) {
        char *argument = NuStrIStr(params[index], "Name");
        if (argument != NULL) {
            name = argument + NuStrLen("Name") + 1;
        } else if ((argument = NuStrIStr(params[index], "Val")) != NULL) {
            argument += NuStrLen("Val") + 1;
            value = NuAToF(argument);
        } else if ((argument = NuStrIStr(params[index], "increment=")) != NULL) {
            value = NuAToF(argument + 10);
            mode = 1;
        } else if ((argument = NuStrIStr(params[index], "decrement=")) != NULL) {
            value = NuAToF(argument + 10);
            mode = -1;
        }
    }
    message = CheckGizAIMessage(gizaimessagesys, name, NULL);
    switch (mode) {
        case 0:
            message->value = value;
            break;
        case 1:
            message->value = value + message->value;
            break;
        case -1:
            message->value = message->value - value;
            break;
    }
}

extern "C" void GizAction_SetAIState(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    i32 index;
    i32 object_index;
    f32 range_squared = 0.0f;
    i32 type_count = 0;
    i32 matching_type = 0;
    NUVEC origin = v000;
    GAMEOBJECT *named_object = NULL;
    char *state_name = NULL;
    i32 types[10];
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "Character");
        if (value != NULL) {
            named_object = GetNamedGameObject(WORLD->ai_sys, value + 10);
        }
        if ((value = NuStrIStr(params[index], "range")) != NULL) {
            range_squared = NuAToF(value + 6);
            range_squared *= range_squared;
        } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
            if (LevelCharacterTypeIDFn != NULL && LevelCharacterGlobalIDFn != NULL) {
                i32 local_type = LevelCharacterTypeIDFn(value + 5);
                if (local_type != 0xff) {
                    i32 global_type = LevelCharacterGlobalIDFn(local_type);
                    if (global_type != 0xff && type_count < 10) {
                        types[type_count++] = global_type;
                    }
                }
            }
        } else if ((value = NuStrIStr(params[index], "State")) != NULL) {
            state_name = value + 6;
        }
    }

    if (state_name == NULL || (type_count <= 0 && !(range_squared > 0.0f))) {
        if (named_object != NULL) {
            named_object->ai_packet.script_processor.next_state = AIStateFind(state_name, named_object->ai_packet.script_processor.script);
        }
        return;
    }
    if (named_object != NULL) {
        origin = named_object->collision_position;
    }
    for (object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index) {
        NUVEC difference;
        f32 distance_squared;
        i32 type_index;
        GAMEOBJECT *object = &Obj[object_index];
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
            !object->creature) {
            continue;
        }
        NuVecSub(&difference, &origin, &object->position);
        distance_squared = difference.x * difference.x + difference.y * difference.y + difference.z * difference.z;
        if (type_count != 0) {
            for (type_index = 0; type_index < type_count; ++type_index) {
                if (object->id == types[type_index]) {
                    matching_type = 1;
                }
            }
            if (matching_type != 0 && range_squared > distance_squared) {
                object->ai_packet.script_processor.next_state = AIStateFind(state_name, ((APIOBJECT *)object)->ai->script_processor.script);
            }
        } else if (range_squared > distance_squared) {
            object->ai_packet.script_processor.next_state = AIStateFind(state_name, object->ai_packet.script_processor.script);
        }
    }
}

extern "C" void GizActions_CompleteLevel(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    char *cutscene_name = NULL;
    struct level_data_s *level = NULL;
    i32 index;
    if (netclient != 0) {
        return;
    }
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "cutscene=");
        if (value != NULL) {
            cutscene_name = value + NuStrLen("cutscene=");
        } else if ((value = NuStrIStr(params[index], "newlevel=")) != NULL) {
            value += NuStrLen("newlevel=");
            level = Level_FindByName(value, NULL);
        }
    }
    if (FreePlay == 0 && cutscene_name != NULL && NewCutScene(NULL, WORLD->cutscene_sys, cutscene_name, 1) != NULL) {
        return;
    }
    if (FreePlay == 0 && level != NULL) {
        GoToNewLevel(level->index);
    } else {
        CompleteLevel(WORLD);
    }
}
