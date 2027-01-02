// legogame/gizactions.cpp: ported from saga-pc.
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

// from lb1 batman/unk_00481b80.cpp
void GizAction_SetGizmoVisibility(void **sys, void *b, char **args, i32 count) {
    i32 i = 0;
    char *name = 0;
    i32 visible = 1;
    i32 type_id = -1;
    for (; i < count; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0) {
            name = s + 5;
        } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
            s += 5;
            type_id = GizmoGetTypeIDByName((gizmosys_s *)(*sys), s);
        } else if (NuStrIStr(args[i], "FALSE") != 0) {
            visible = 0;
        }
    }
    if (name != 0) {
        gizmo_s *gizmo = (gizmo_s *)GizmoFindByName((gizmosys_s *)(*sys), type_id, name);
        if (gizmo != 0) {
            GizmoSetVisibility((gizmosys_s *)(*sys), gizmo, visible, 1);
        }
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

struct FlowBox47d540 {
    u8 pad0[0xa];
    u16 enabled : 1; // 0x0a
    u16 : 7;
    u16 started : 1;
    u16 : 7;
    u8 padc[0x1c - 0xc];
    char *name; // 0x1c
};

struct Flow47d540 {
    i32 a;
    i32 count;            // 0x04
    FlowBox47d540 *boxes; // 0x08
};

// from lb1 batman/unk_00481b80.cpp
void GizAction_EnableFlowBox(Flow47d540 *flow, void *box, char **params, i32 count) {
    i32 i = 0;
    char *name = NULL;
    i32 enable = 1;
    for (; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            name = value + 5;
        } else if (NuStrICmp(params[i], "FALSE") == 0) {
            enable = 0;
        }
    }
    if (flow != NULL && name != NULL) {
        for (i32 j = 0; j < flow->count; ++j) {
            if (flow->boxes[j].name != NULL && NuStrICmp(flow->boxes[j].name, name) == 0) {
                flow->boxes[j].enabled = enable;
                if (enable == 0) {
                    flow->boxes[j].started = 0;
                }
            }
        }
    }
}

// from lb1 batman/unk_00481b80.cpp
void GizAction_ActivateGizmo(void **sys, void *b, char **args, i32 count) {
    i32 i = 0;
    char *name = 0;
    i32 active = 1;
    i32 type_id = -1;
    for (; i < count; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0) {
            name = s + 5;
        } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
            s += 5;
            type_id = GizmoGetTypeIDByName((gizmosys_s *)(*sys), s);
        } else if (NuStrIStr(args[i], "FALSE") != 0) {
            active = 0;
        }
    }
    if (name != 0) {
        gizmo_s *gizmo = (gizmo_s *)GizmoFindByName((gizmosys_s *)(*sys), type_id, name);
        if (gizmo != 0) {
            GizmoActivate((gizmosys_s *)(*sys), gizmo, active, 1);
        }
    }
}

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);
extern i32 buildit_gizmotype_id;
extern i32 dig_gizmotype_id;
extern "C" void GizBuildIt_KillParts(struct GIZBUILDIT_s *buildit);

struct GameObject_s {
    u8 pad0[0x1fc - 0x0];
    u32 flags1fc;
    u8 pad200[0x257 - 0x200];
    char b257;
    u8 pad258[0x3c8 - 0x258];
    u8 b3c8;
    u8 pad3c9[0x9a8 - 0x3c9];
    struct TECHNO_s *techno; // 0x9a8
    u8 pad9ac[0x15b0 - 0x9ac];
};

void ReleaseTakeOver(GameObject_s *obj, i32 a);

// from lb1 legogame/unk_00481b80.cpp
void GizAction_ActivateChar(void **flow, void *b, char **params, i32 count) {
    char *name = 0;
    i32 activate = 1;
    i32 has_roty = 0;
    char *buildit = 0;
    char *mechanic = 0;
    char *world = (char *)WorldInfo_CurrentlyActive();
    i32 roty = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != 0) {
            name = value + sizeof("name=") - 1;
        } else if (NuStrICmp(params[i], "TRUE") == 0) {
            activate = 1;
        } else if (NuStrICmp(params[i], "FALSE") == 0) {
            activate = 0;
        } else if ((value = NuStrIStr(params[i], "buildit=")) != 0) {
            value += sizeof("buildit=") - 1;
            void **gizmo = (void **)GizmoFindByName((GIZMOSYS *)(*flow), buildit_gizmotype_id, value);
            if (gizmo != 0 && *gizmo != 0) {
                buildit = (char *)*gizmo;
            }
        } else if ((value = NuStrIStr(params[i], "mechanic=")) != 0) {
            value += sizeof("mechanic=") - 1;
            void **gizmo = (void **)GizmoFindByName((GIZMOSYS *)(*flow), dig_gizmotype_id, value);
            if (gizmo != 0 && *gizmo != 0) {
                mechanic = (char *)*gizmo;
            }
        } else if ((value = NuStrIStr(params[i], "roty=")) != 0) {
            value += sizeof("roty=") - 1;
            roty = (i32)(NuAToI(value) * 182.04444885253906);
            has_roty = 1;
        }
    }
    if (activate != 0) {
        if (name != 0) {
            char *pos = 0;
            if (buildit != 0) {
                pos = buildit + 0x34;
                if (has_roty == 0) {
                    roty = *(u16 *)(buildit + 0x74);
                }
            }
            if (mechanic != 0) {
                pos = mechanic + 0x10;
            }
            if (ActivateCharacter(name, (NUVEC *)pos, roty) == 0 && buildit != 0) {
                GizBuildIt_KillParts((struct GIZBUILDIT_s *)buildit);
            }
        }
    } else if (name != 0) {
        if (((char *)Player[0]) != 0 && (*(u32 *)(((char *)Player[0]) + 0x1fc) & 0x1000) && *(u8 *)(((char *)Player[0]) + 0x257) == 0 &&
            *(u8 *)(((char *)Player[0]) + 0x3c8) != 0xff) {
            char *c = (char *)(*(char **)(*(char **)(world + 0x2bc4) + 0x224)) + *(u8 *)(((char *)Player[0]) + 0x3c8) * 0xa8;
            if (c != 0 && NuStrICmp(c, name) == 0) {
                ReleaseTakeOver((GameObject_s *)Player[0], 0);
            }
        }
        if (((char *)Player[1]) != 0 && (*(u32 *)(((char *)Player[1]) + 0x1fc) & 0x1000) && *(u8 *)(((char *)Player[1]) + 0x257) == 0 &&
            *(u8 *)(((char *)Player[1]) + 0x3c8) != 0xff) {
            char *c = (char *)(*(char **)(*(char **)(world + 0x2bc4) + 0x224)) + *(u8 *)(((char *)Player[0]) + 0x3c8) * 0xa8;
            if (c != 0 && NuStrICmp(c, name) == 0) {
                ReleaseTakeOver((GameObject_s *)Player[1], 0);
            }
        }
        DeactivateCharacter(name);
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

struct Operator0047dc60 {
    u8 gap0[0x9c5 - 0x0];
    u8 character_context;
};

struct GizWorld00482aa0 {
    u8 gap0[0x2ad8 - 0x0];
    void *gizmo_sys;
};

struct Techno0047dc60 {
    u8 gap0[0x7e - 0x0];
    u8 movement;
    u8 target_mode;
    u8 pad80[0x87 - 0x80];
    u8 f8b_0 : 3;
    u8 complete : 1;
    u8 f8b_4 : 4;
    char target_name[0x10];
    u8 pad98[0xb4 - 0x98];
    void *controlled;
};

extern "C" void GameCam_Blend(GAMECAMERA *camera, f32 duration, f32 curve, i32 mode);
struct TechnoTarget_s;

// from lb1 legogame/unk_00481b80.cpp
void GizAction_ChangeTechnoTgt(void *flow, void *box, char **params, i32 count) {
    char *techno_name = 0;
    char *target_name = 0;
    char old_name[16] = {0};
    i32 target_kind = 0;
    Operator0047dc60 *operator_object = 0;
    u8 movement = 0xff;
    for (i32 index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "techno=");
        if (value != 0) {
            techno_name = value + NuStrLen("techno=");
        } else if ((value = NuStrIStr(params[index], "target=")) != 0) {
            target_name = value + NuStrLen("target=");
        } else if (NuStrICmp(value, "Move_Waggle") == 0) {
            movement = 1;
        } else if (NuStrICmp(value, "Move_Spin") == 0) {
            movement = 2;
        } else if (NuStrICmp(value, "Move_Horizontal") == 0) {
            movement = 4;
        } else if (NuStrICmp(value, "Move_Vertical") == 0) {
            movement = 3;
        } else if (NuStrICmp(value, "Move_Hold") == 0) {
            movement = 0;
        } else if (NuStrICmp(params[index], "GIZMO") == 0) {
            target_kind = 3;
        } else if (NuStrICmp(params[index], "HSPECIAL") == 0) {
            target_kind = 2;
        } else if (NuStrICmp(params[index], "CREATURE") == 0) {
            target_kind = 1;
        } else if (NuStrICmp(params[index], "NO_TARGET") == 0) {
            target_kind = -1;
        }
    }
    if (techno_name == 0 || (target_name == 0 && target_kind != -1)) {
        return;
    }
    void **gizmo =
        (void **)GizmoFindByName((GIZMOSYS *)((((GizWorld00482aa0 *)WORLD)->gizmo_sys)),
                                 GizmoGetTypeIDByName((GIZMOSYS_s *)(((GizWorld00482aa0 *)WORLD)->gizmo_sys), "Techno"), techno_name);
    Techno0047dc60 *techno = (Techno0047dc60 *)(gizmo != 0 ? *gizmo : 0);
    if (techno == 0) {
        return;
    }
    if (movement != 0xff) {
        techno->movement = movement;
    }
    if (target_kind == -1) {
        Techno_FindOperator(techno->controlled, 0, (gameobject_s **)&operator_object);
        techno->controlled = 0;
        NuStrCpy(techno->target_name, "");
        techno->complete = 0;
        techno->target_mode = 0;
        if (operator_object != 0) {
            operator_object->character_context = 0xff;
        }
    }
    void *old_controlled = techno->controlled;
    NuStrCpy(old_name, techno->target_name);
    i32 old_complete = techno->complete;
    techno->controlled = 0;
    NuStrNCpy(techno->target_name, target_name, sizeof(techno->target_name));
    techno->target_mode = (u8)target_kind;
    techno->complete = 0;
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    if (Technos_FindTgt((TECHNO *)techno) == 0) {
        techno->target_mode = 0;
        if (Technos_FindTgt((TECHNO *)techno) == 0) {
            NuStrCpy(techno->target_name, old_name);
            techno->complete = old_complete;
            techno->target_mode = (u8)target_kind;
            techno->controlled = old_controlled;
        }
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

struct GIZFLOW_s {          // size 0x10
    GIZMOSYS_s *gizmo_sys;  // 0x0
    i32 flowbox_count;      // 0x4
    FLOWBOX *flowboxes;     // 0x8
    u8 frame;               // 0xc
    u8 pointers_need_reset; // 0xd
};
struct FLOWBOX_s;

struct LEVELDATA_s483510 {
    char pad0[0x62];
    i16 idx;
};

// from lb1 legogame/unk_00481b80.cpp
void GizActions_GoToNewLevel(GIZFLOW_s *unused0, FLOWBOX_s *unused1, char **params, int count) {
    LEVELDATA_s483510 *level = 0;
    LEVELDATA_s483510 *freeplay_level = 0;
    char *cutscene = 0;
    for (i32 index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "freeplay_level=");
        if (value != 0) {
            value += NuStrLen("freeplay_level=");
            freeplay_level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
        } else if ((value = NuStrIStr(params[index], "level=")) != 0) {
            value += NuStrLen("level=");
            level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
        } else if ((value = NuStrIStr(params[index], "cutscene=")) != 0) {
            cutscene = value + NuStrLen("cutscene=");
        }
    }
    if (FreePlay == 0 && cutscene != 0 &&
        ((void *(*)(void *, void *, char *, i32))NewCutScene)(0, *(void **)((u8 *)WORLD + 0x2ac0), cutscene, 0) != 0) {
        return;
    }
    if (netclient == 0) {
        if (FreePlay != 0 && freeplay_level != 0) {
            GoToNewLevel(freeplay_level->idx);
            return;
        }
        if (level != 0) {
            GoToNewLevel(level->idx);
        }
    }
}
