// legogame/gameai.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/ai/game/aipathcnxhelper.h"
#include "legoapi/ai/game/starwars_gameai.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmos/door/zipups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/object/gizobstacles.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/gizmos/transport/gizportal.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/gizmos/traps/gizturret.h"
#include "legoapi/gizmos/trigger/ai.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/items/objects/gameobjects_types.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/menus/screens/arcade.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/hub.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuspline.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/nulist.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include <float.h>
#include <string.h>
#include <stdio.h>
#include "legoapi/props/objects/tightrope.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 GameAIActionParseSpeed(char *name, u8 *speed) {
    if (NuStrICmp(name, "RUN") == 0) {
        *speed = AI_ACTION_SPEED_RUN;
        return 1;
    }
    if (NuStrICmp(name, "WALK") == 0) {
        *speed = AI_ACTION_SPEED_WALK;
        return 1;
    }
    if (NuStrICmp(name, "TIPTOE") == 0) {
        *speed = AI_ACTION_SPEED_TIPTOE;
        return 1;
    }
    return 0;
}

f32 GetCharacterGoalSpeed(APIOBJECT *object) {
    if (object == NULL || object->ai == NULL) {
        return 0.0f;
    }
    switch (object->ai->goal_speed_mode) {
        case 0:
            return object->character_data->game_character->run_speed * FRAMETIME;
        case 1:
            return object->character_data->game_character->walk_speed * FRAMETIME;
        case 2:
            return object->character_data->game_character->tiptoe_speed * FRAMETIME;
        default:
            return 0.0f;
    }
}

APIOBJECT *GetNamedAPIObject(void *system_pointer, char *name) {
    AISYS *system;
    GAMEOBJECT *object;
    AICREATURE *creature;
    i32 index;
    char player_name[64];
    system = (AISYS *)system_pointer;
    object = NULL;
    if (system != NULL) {
        for (index = 0; index < HIGHGAMEOBJECT; index++) {
            if ((Obj[index].flags_1fc & APIOBJECT_FLAG_IN_USE) == 0) {
                continue;
            }
            if (Obj[index].creature && Obj[index].ai_packet.creature_index != AIPACKET_NO_CREATURE) {
                creature = &system->creatures[Obj[index].ai_packet.creature_index];
                if (creature != NULL && NuStrICmp(creature->name, name) == 0) {
                    object = &Obj[index];
                    break;
                }
            }
            if (NuStrICmp(Obj[index].character_data->name, name) == 0) {
                object = &Obj[index];
                break;
            }
        }
    }
    if (object != NULL) {
        return (APIOBJECT *)object;
    }
    if (NuStrICmp(name, "player") == 0) {
        object = player;
    } else if (NuStrICmp(name, "player_2") == 0) {
        object = player != Player[0] ? Player[0] : Player[1];
    } else {
        for (index = 0; index < 8; index++) {
            if (Player[index] == NULL) {
                continue;
            }
            sprintf(player_name, "Player%d", index);
            if (NuStrICmp(player_name, name) == 0) {
                object = Player[index];
                break;
            }
        }
    }
    if (object != NULL) {
        return (APIOBJECT *)object;
    }
    return NULL;
}

NUVEC *FUN_00443600(char *ctx, char *obj) {
    if (ctx == NULL || obj == NULL) {
        return NULL;
    }
    u8 idx = *(u8 *)(obj + 0x138);
    if (idx == 0xff) {
        return NULL;
    }
    if ((*(u32 *)(obj + 0x1f4) & 8) == 0) {
        char *e = *(char **)(ctx + 0x224) + idx * 0xa8;
        u8 b = *(u8 *)(obj + 0x149);
        NUVEC v;
        v.x = (f32)((b + 1) / 2) * *(f32 *)(e + 0x5c);
        if (b & 1) {
            v.x = -v.x;
        }
        v.y = 0.0f;
        v.z = (f32) * (u8 *)(obj + 0x14a) * -*(f32 *)(e + 0x60);
        NuVecRotateY(&v, &v, *(i32 *)(e + 0x2c));
        NuVecAdd((NUVEC *)(obj + 0xf8), &v, (NUVEC *)(e + 0x20));
        *(u32 *)(obj + 0x1f4) |= 8;
    }
    return (NUVEC *)(obj + 0xf8);
}

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

void FUN_00443710(char *obj, i32 version) {
    char tag[8];
    VARIPTR cursor;
    i32 i;
    i32 j;
    i32 k;
    if (version <= 11 && *(u8 **)(obj + 0x21c) != NULL) {
        for (i = 0; i < **(u8 **)(obj + 0x21c); i++) {
            char *ent = (*(char ***)(*(char **)(obj + 0x21c) + 4))[i];
            for (j = 0; j < *(u16 *)(ent + 0x12); j++) {
                i32 *slot = (i32 *)(*(char **)(ent + 0x80) + j * 0x28);
                for (k = 0; k < 2; k++) {
                    slot[k] = 0;
                    slot[k + 2] = 0;
                }
            }
        }
    }
    i32 len = EdFileReadChar();
    if (len != 0 && len <= 8) {
        EdFileRead(tag, len);
        if (NuStrICmp(tag, "LEGO") == 0) {
            EdFileReadInt();
            *(void **)(obj + 0x1694) = AISysBufferAlloc(&cursor, (VARIPTR *)(obj + 4), 4);
        }
    }
}

extern "C" i32 GameFindAlternativeSpecialObject(AISYS *system, nuhspecial_s *special) {
    return EquivalentObject_Find(WorldInfo_CurrentlyActive(), special);
}

APIOBJECT *GameAPIOBJECTFromObjID(u8 object_id) {
    GAMEOBJECT *object;
    u32 flags;
    if (object_id < HIGHGAMEOBJECT) {
        object = &Obj[object_id];
        flags = object->flags_1fc_word;
        if ((flags & APIOBJECT_FLAG_IN_USE) == 0) {
            return NULL;
        }
        if ((flags & APIOBJECT_FLAG_CHARACTER) == 0 && object->ai_packet.reset_mode != AIPACKET_RESET_IN_CRATE) {
            return NULL;
        }
        if (object->dead != 0 && !(object->invulnerable_timer > 0.0f)) {
            return NULL;
        }
        return (APIOBJECT *)object;
    }
    return NULL;
}

void GameAISysSetGame(void) {
    AIPathCnxHelperSysInitFn = NULL;
    if (StartupGameFlag0 != 0) {
        Indy_GameAISysInit();
    } else if (StartupGameFlag1 != 0) {
        StarWars_GameAISysInit();
    } else {
        Batman_GameAISysInit();
    }
}

void SetSpecialMove(GAMEOBJECT *object, AIPATHNODE *node, AIPATHNODE *source, i8 type) {
    object->special_move_timer = 0.0f;
    object->ai_packet.special_move_node = node;
    object->helper_type = (u8)type;
    object->helper_wait = 0;
    object->special_move_source = source;
}

void AIPathCnxControlSysReset(AI_CONTROL_SYSTEM *system) {
    i32 index;
    if (system == NULL) {
        return;
    }
    memset(&system->available, 0, sizeof(system->available));
    memset(&system->active, 0, sizeof(system->active));
    memset(system->controllers, 0, (u32)system->capacity * sizeof(AI_CONTROL_SLOT));
    for (index = 0; index < system->capacity; ++index) {
        NuLinkedListAppend(&system->available, &system->controllers[index].links);
    }
}

extern "C" void AIPathCnxControllerDestroy(AI_CONTROL_SYSTEM *system, AI_CONTROL_SLOT *controller) {
    if (system != NULL && controller != NULL) {
        NuLinkedListRemove(&system->active, &controller->links);
        memset(controller, 0, sizeof(*controller));
        NuLinkedListAppend(&system->available, &controller->links);
    }
}
