// legogame/gameai.cpp: ported from saga-pc.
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

struct CharModelView {
    char pad0[4];
    void *hierarchy;
    char pad8[0x6c - 8];
};

struct CharRangeView {
    u8 pad0[0xa0 - 0x0];
    f32 view_range;
    f32 hear_distance;
    f32 max_view_height;
    f32 min_view_height;
};

struct CharNameView {
    char pad0[0xc];
    char *name;
    char pad10[0x24 - 0x10];
    CharRangeView *range; // 0x24
    char pad28[0x48 - 0x28];
};

struct CharSysNameView {
    i32 count;
    char pad4[0x18 - 4];
    CharModelView *models; // 0x18
    i16 *model_index;      // 0x1c
    CharNameView *chars;   // 0x20
};

// from lb1 legogame/gameai_unk.cpp
f32 FUN_00443360(i32 id) {
    if (id == -1) {
        return 0.0f;
    }
    return ((CharSysNameView *)apicharsys)->chars[id].range->view_range;
}

// from lb1 legogame/gameai_unk.cpp
f32 FUN_00443390(i32 id) {
    if (id == -1) {
        return 0.0f;
    }
    return ((CharSysNameView *)apicharsys)->chars[id].range->hear_distance;
}

// from lb1 legogame/gameai_unk.cpp
f32 FUN_004433c0(i32 id) {
    if (id == -1) {
        return 0.0f;
    }
    return ((CharSysNameView *)apicharsys)->chars[id].range->max_view_height;
}

// from lb1 legogame/gameai_unk.cpp
f32 FUN_004433f0(i32 id) {
    if (id == -1) {
        return 0.0f;
    }
    return ((CharSysNameView *)apicharsys)->chars[id].range->min_view_height;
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

u32 Techno_GetFlag25(struct TechnoFlagView *t);
extern const f32 g_unk00851120;

struct GameObject_s {
    u8 pad0[0x15b0 - 0x0];
};

extern "C++" i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
void ResetPlayerMoves(GameObject_s *object_);

// from lb1 legogame/gameai_unk.cpp
i32 FUN_00443850(char *ai) {
    if (*(u8 *)(ai + 0x257) == 0 && !(*(u8 *)(*(char **)(ai + 4) + 0x166) & 1) && (*(u32 *)(ai + 0x1fc) & 0x2000) &&
        !(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x400000)) {
        if (*(u8 *)(*(char **)ai + 0x9c5) != 0x2b && *(u32 *)(*(char **)ai + 0x1140) == 0 && *(f32 *)(ai + 0x1d8) > 2.0f) {
            if (!(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x200000)) {
                StartBigJump(*(GameObject_s **)ai, (nuvec_s *)(ai + 0x1cc), 0, 0.5f, 1.0f, 0, 0);
                return 0;
            }
            *(nuvec_s *)(ai + 0x8c) = *(nuvec_s *)(ai + 0x1cc);
            *(nuvec_s *)(ai + 0x5c) = *(nuvec_s *)(ai + 0x1cc);
            *(nuvec_s *)(ai + 0x68) = *(nuvec_s *)&v000;
            ResetPlayerMoves((GameObject_s *)(*(void **)ai));
            *(f32 *)(ai + 0x1d8) = 0.0f;
        }
    }
    return 0;
}

extern "C++" i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
void ResetPlayerMoves(GameObject_s *object_);

// from lb1 legogame/gameai_unk.cpp
i32 AIBigJumpToDestination(char *ai, nuvec_s *destination) {
    if (destination != NULL && ai != NULL && *(char **)ai != NULL && *(u8 *)(ai + 0x257) == 0 && *(u8 *)(*(char **)ai + 0x9c5) != 0x2b) {
        if (*(u32 *)(*(char **)ai + 0x1140) != 0) {
            SnapCreaturePos((GAMEOBJECT *)(*(GameObject_s **)ai), destination, 0, NULL, 0);
        } else if (!(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x200000)) {
            StartBigJump(*(GameObject_s **)ai, destination, 0, 0.5f, 1.0f, 0, 0);
        } else {
            *(nuvec_s *)(ai + 0x8c) = *destination;
            *(nuvec_s *)(ai + 0x5c) = *destination;
            *(nuvec_s *)(ai + 0x68) = v000;
            ResetPlayerMoves((GameObject_s *)(*(void **)ai));
            *(f32 *)(ai + 0x1d8) = 0.0f;
        }
    }
    return 1;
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

struct AIACTIONENTRY_s;
struct AICONDITIONENTRY_s;
void RegisterAIScriptActions(AIACTIONENTRY_s *);
char FindStoryCharByName(char *name);
char SpecialRouteCharacterTypeID(char *name);
i32 LevelCharacterGlobalID(u8 index);
i16 FindCharItemByName(i32 a, const char *name);
extern AIACTIONENTRY_s g_unk0090e040[];
extern AICONDITIONENTRY_s g_unk0090d6b8[];
void FUN_00678ea0(AICONDITIONENTRY_s *entries);
void FUN_0067d570(u8 (*function)(char *));
void FUN_0067d580(void *function);
void FUN_0067d590(void *function);
void FUN_0067d5a0(void *function);
void FUN_0067d5b0(void *function);
void FUN_0067d5c0(void *function);
void FUN_0067d5d0(void *function);
void FUN_0067d5f0(void *function);
void FUN_0067d600(void *function);
void FUN_0067d610(void *function);
void FUN_0067d6a0(void *function);
void FUN_0067d6b0(void *function);
void FUN_0067d6c0(void *function);
void FUN_0067d6d0(void *function);
void FUN_0067d640(void *function);
void FUN_0067d670(void *function);
void FUN_0067d680(void *function);
void FUN_0067d690(void *function);
void FUN_0067d620(void *function);
void FUN_0067d630(void *function);
void SetUnk00ad78b8(i32 function);
void SetUnk00ad78bc(i32 function);
extern "C" void Indy_GameAISysInit(void);
extern "C" void StarWars_GameAISysInit(void);
extern "C" void Batman_GameAISysInit(void);
char *FUN_00442d90(u8 index);
char *FUN_00442de0(u8 index);
i32 FUN_00443050(char *name);
char *FUN_004431d0(i32 id);
void *FUN_00443200(i32 id);
extern "C" void ClearAICreatures(void);
f32 FUN_00443360(i32 id);
f32 FUN_00443390(i32 id);
f32 FUN_004433c0(i32 id);
f32 FUN_004433f0(i32 id);
const char *FUN_00442f30(i32 a, i16 b);
extern const char *(*g_unk00ad78a4)(i32, i16);
extern i32 (*g_unk00ad78a8)(i32, char *);
extern i32 g_unk009b5598;
extern i32 g_unk00935184;
extern "C" f32 default_path_heighttol;
extern u8 AiLoadActivationDifficulty;
extern f32 AiLoadMinimumRespawnTime;
extern f32 AiLoadMaximumRespawnTime;

void FUN_004e6fc0(void);
extern "C" void SetScriptErrorLevel(u32);

void FUN_00443bb0(void) {
    RegisterAIScriptActions(g_unk0090e040);
    FUN_00678ea0(g_unk0090d6b8);
    FUN_0067d570((u8(*)(char *))FindStoryCharByName);
    if (g_unk009b5598 != 0) {
        FUN_0067d580(SpecialRouteCharacterTypeID);
    }
    FUN_0067d590(FUN_00442d90);
    if (g_unk009b5598 != 0) {
        FUN_0067d5a0(FUN_00442de0);
    }
    FUN_0067d5b0(LevelCharacterGlobalID);
    FUN_0067d5c0(FUN_00443050);
    FUN_0067d5d0(FUN_004431d0);
    FUN_0067d5f0(FUN_00443200);
    FUN_0067d600(ClearAICreatures);
    FUN_0067d610(GetCharacterGoalSpeed);
    FUN_0067d6a0(FUN_00443360);
    FUN_0067d6b0(FUN_00443390);
    FUN_0067d6c0(FUN_004433c0);
    FUN_0067d6d0(FUN_004433f0);
    FUN_0067d640(FUN_00443710);
    FUN_0067d670(GameAIActionParseSpeed);
    FUN_0067d680(FUN_00443850);
    FUN_0067d690(AIBigJumpToDestination);
    FUN_0067d620(GameFindAlternativeSpecialObject);
    FUN_0067d630(GameAPIOBJECTFromObjID);
    SetUnk00ad78b8((i32)GetNamedAPIObject);
    SetUnk00ad78bc((i32)FUN_00443600);
    if (g_unk00935184 != 0) {
        g_unk00ad78a4 = FUN_00442f30;
        g_unk00ad78a8 = (i32(*)(i32, char *))FindCharItemByName;
    }
    default_path_heighttol = 0.2f;
    AiLoadActivationDifficulty = 1;
    AiLoadMinimumRespawnCount = 0;
    AiLoadMinimumRespawnTime = 0.0f;
    AiLoadMaximumRespawnCount = 0;
    AiLoadMaximumRespawnTime = 0.0f;
    SetScriptErrorLevel(1);
    AIPathCnxHelperSysInitFn = NULL;
    if (StartupGameFlag0 != 0) {
        Indy_GameAISysInit();
    } else if (StartupGameFlag1 != 0) {
        StarWars_GameAISysInit();
    } else {
        Batman_GameAISysInit();
    }
    FUN_004e6fc0();
}

typedef struct AIACTIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    u8 pad8;       // 0x8
    u8 registered; // 0x9
    u16 id;        // 0xa
} AIACTIONENTRY;

void RegisterAIScriptActions(AIACTIONENTRY_s *);
extern AIACTIONENTRY_s g_unk0093bb98[273];

typedef struct AICONDITIONENTRY_s {
    char *name;    // 0x0
    void *eval_fn; // 0x4
    void *init_fn; // 0x8
} AICONDITIONENTRY;

void FUN_006a1940(AICONDITIONENTRY_s *);
extern AICONDITIONENTRY_s g_unk0093b148[220];
void FUN_006a6130(u8 (*v)(char *name));
char FindStoryCharByName(char *name);
void FUN_006a6140(void *);
char SpecialRouteCharacterTypeID(char *name);
void FUN_006a6150(void *);
char *FUN_00446fd0(u8 index);
void FUN_006a6160(void *);
char *FUN_00447020(u8 id);
void FUN_006a6170(void *);
i32 LevelCharacterGlobalID(u8 index);
void FUN_006a6180(void *);
i32 FUN_004472a0(char *name);
void FUN_006a6190(void *);
char *FUN_00447300(i32 id);
void FUN_006a61b0(void *);
void *FUN_00447330(i32 id);
void FUN_006a61c0(void *);
void FUN_0041e3e0();
void FUN_006a61d0(void *);
void FUN_006a6260(void *);
f32 FUN_004474a0(i32 id);
void FUN_006a6270(void *);
f32 FUN_004474d0(i32 id);
void FUN_006a6280(void *);
f32 FUN_00447500(i32 id);
void FUN_006a6290(void *);
f32 FUN_00447530(i32 id);
void FUN_006a6200(void *);
void FUN_00447850(char *obj, i32 version);
void FUN_006a6230(void *);
void FUN_006a6240(void *);
i32 FUN_00447990(char *ai);
void FUN_006a6250(void *);
void FUN_006a61e0(void *);
void FUN_006a61f0(void *);
void *FUN_00447c70(u8 id);
void SetUnk00ad695c(i32);
void SetUnk00ad6960(i32);
NUVEC *FUN_00447740(char *ctx, char *obj);
extern i32 g_unk00962144;
extern void *g_unk00ad6948;
const char *FUN_00447180(i32 charidx, i16 item);
extern i32 (*g_unk00ad694c)(i32 type, char *name);
i16 FindCharItemByName(i32 charidx, const char *name);
extern "C" void SetScriptErrorLevel(u32);
extern i32 g_unkac74ec;

struct SECURITYDOORTYPE_s {
    char *name;
    u16 unk04;
    i16 anim0;
    u16 unk08;
    i16 anim1;
    u16 unk0c;
    i16 anim2;
    u16 unk10;
    i16 anim3;
    u16 unk14;
    i16 anim4;
    u16 unk18;
    u16 unk1a;
    f32 unk1c[3];
    f32 unk28[3];
    f32 hold[3];
    i32 unk40;
    u32 type_flags;
    char *sfx_name[2];
    u16 unk50;
    i16 anim5;
    f32 offset[3];
    u16 unk60;
    u16 unk62;
    void *callback;
    void *callback2;
    i32 unk6c;
    f32 unk70[4];
    u16 sfx[2];
    f32 unk84;
    f32 unk88;
    u8 pad8c[0xdd - 0x8c];
};

void SecurityDoorType_SetTable(SECURITYDOORTYPE_s *);
extern SECURITYDOORTYPE_s g_unk00937be0[3];

void SetSpecialMove(GAMEOBJECT *object, AIPATHNODE *node, AIPATHNODE *source, i8 type) {
    object->special_move_timer = 0.0f;
    object->ai_packet.special_move_node = node;
    object->helper_type = (u8)type;
    object->helper_wait = 0;
    object->special_move_source = source;
}

struct UnkAIResetView {
    u8 pad0[0x418 - 0x0];
    u32 f418;
    u8 pad41c[0x152a - 0x41c];
    u8 b152a;
    u8 b152b;
    u8 pad152c[0x1534 - 0x152c];
    f32 f1534;
    u32 f1538;
};

// from lb1 legogame/gameai_unk.cpp
void ClearSpecialMove(UnkAIResetView *o) {
    o->f1534 = 1.0f;
    o->f418 = 0;
    o->b152a = 0;
    o->b152b = 0;
    o->f1538 = 0;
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

struct Ai447fb0Controller {
    NULISTLNK links;  // 0x0
    void *connection; // 0x8

    union {
        void *target; // 0xc
        f32 xz_range;
        nuhspecial_s special;
        i32 fake_animation_id;
    };

    i32 gizmo_output; // 0x18
    u32 on_flags;     // 0x1c
    u32 off_flags;    // 0x20
    u8 pad24[0xa4 - 0x24];
    u8 target_type; // 0xa4
    u8 path_index;  // 0xa5

    union {
        struct {
            u16 direction : 1; // 0xa6
            u16 flags_rest : 15;
        };

        u16 flags_word; // 0xa6
    };
};

struct Ai447fb0System {
    u8 pad0[8];
    NULISTHDR available; // 0x8
    NULISTHDR active;    // 0x10
};

struct Ai447fb0PathSys {
    u8 count;
    u8 pad1[3];
    void **paths; // 0x4
};

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

struct Ai447fb0Ai {
    u8 pad0[0x21c];
    Ai447fb0PathSys *path_sys; // 0x21c
    u8 pad220[0x16a0 - 0x220];
    nugscn_s *scene; // 0x16a0 (only read through the 0x16a0 offset)
};

struct AIPATHCNX_s {                 // size 0x28
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    u32 unknown_24;                  // 0x24
};

struct AIPATHNODE_s {            // size 0x5c
    char *name;                  // 0x00
    NUVEC position;              // 0x04
    f32 radius;                  // 0x10
    f32 radius_squared;          // 0x14
    f32 min_height;              // 0x18
    f32 min_height_offset;       // 0x1c
    f32 max_height;              // 0x20
    f32 max_height_offset;       // 0x24
    u8 connection_count;         // 0x28
    u8 flags;                    // 0x29
    u8 has_special;              // 0x2a
    u8 runtime_flags;            // 0x2b
    i16 path_flags;              // 0x2c
    u8 distance_cache_nodes[2];  // 0x2e
    u8 special_route_index;      // 0x30
    u8 pad_31[3];                // 0x31
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

struct AIPATHROUTE_s {     // size 0x28
    char *name;            // 0x00
    u8 *node_routes;       // 0x04
    u8 *node_directions;   // 0x08
    u8 *exit_nodes;        // 0x0c
    u8 route_count;        // 0x10
    u8 exit_node_count;    // 0x11
    u8 pad_12[2];          // 0x12
    u8 **route_nodes;      // 0x14
    u32 character_mask[4]; // 0x18
};

// TCS layouts (saga-pc gameapi/ai/aisys/aisys.h), grown to LB1's sizes.
struct AIPATHNODELINK_s {    // size 0x4
    u8 node_index;           // 0x0
    u8 unknown_1;            // 0x1
    i16 special_route_index; // 0x2
};

struct AIPATH_s {                     // size 0xa8
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};

struct AIPATHSPECIALROUTE_s { // size 0x8
    u8 path_count;            // 0x0
    u8 pad01[3];
    AIPATH_s **paths; // 0x4
};

struct AIPATHSYS_s {                      // size 0x10
    u8 path_count;                        // 0x00
    u8 pad01;                             // 0x01
    u16 special_route_count;              // 0x02
    AIPATH_s **paths;                     // 0x04
    AIPATH_s *active_path;                // 0x08
    AIPATHSPECIALROUTE_s *special_routes; // 0x0c
};

struct AICREATURE_s {
    u8 pad0[0x54 - 0x0];
    u8 count; // 0x54
    u8 pad55[0xa8 - 0x55];
};

struct AILOCATOR_s {      // size 0x44
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[4];          // 0x40
};

struct AILOCATORSET_s {
    u8 pad0[0x1c - 0x0];
};

struct AIAREA_s {
    u8 pad0[0x40 - 0x0];
};
struct AILOCALMESSAGE_s;

struct Unk_AIPacketObj {
    u8 pad0[0x4 - 0x0];
    struct AISCRIPTPROCESS_s *ai; // 0x4
    u8 pad8[0x25c - 0x8];
};

typedef Unk_AIPacketObj APIOBJECT_s;

struct AIROW_s {                  // size 0x38
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[2];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    };
};

struct AIGROUP_s {       // size 0x144
    APIOBJECT_s *leader; // 0x000
    i16 rotation_speed;  // 0x004
    u8 row_count;        // 0x006
    u8 member_count;     // 0x007
    u8 count_across;     // 0x008
    u8 pad09[3];
    APIOBJECT_s *members[16]; // 0x00c
    i32 member_is_alive;      // 0x04c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    };

    AIROW_s rows[4]; // 0x054
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

struct AISYS_s {                  // size 0x16a4
    void *storage;                // 0x00
    VARIPTR storage_end;          // 0x04
    VARIPTR storage_cursor;       // 0x08
    i32 storage_size;             // 0x0c
    u8 pad10[0x21c - 0x10];       // 0x10
    AIPATHSYS_s *path_sys;        // 0x21c
    i32 creature_count;           // 0x220
    AICREATURE_s *creatures;      // 0x224
    NULISTHDR scripts;            // 0x228
    i32 locator_count;            // 0x230
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
    i32 area_count;               // 0x240
    AIAREA_s *areas;              // 0x244
    AIGROUP_s groups[16];         // 0x248
    i32 antinode_count;           // 0x1688
    AIANTINODE *antinodes;        // 0x168c
    u8 pad1690[0x1698 - 0x1690];
    APIOBJECT_s *player_1; // 0x1698
    APIOBJECT_s *player_2; // 0x169c
    nugscn_s *scene;       // 0x16a0
};

void *CutScene_FindInst(cutsys_s *system, char *name);
struct Unk005cab70Obj;
char *FUN_005cab70(Unk005cab70Obj *obj, const char *name);
struct GIZDIG_s;
GIZDIG_s *GizDigs_FindDig(WORLDINFO_s *world, char *name);
extern i32 grapple_gizmotype_id;
NULISTLNK *NuListGetHead(NULISTHDR *list);
struct NuListHdrView;
struct NuListLnkView;
extern "C" void NuListRemove(NuListHdrView *list, NuListLnkView *node);
extern "C" void NuListAppend(NuListHdrView *list, NuListLnkView *node);

// from lb1 legogame/gameai_unk.cpp
Ai447fb0Controller *FUN_00443eb0(Ai447fb0System *system, Ai447fb0Ai *ai, AIPATH_s *path, char *from, char *to, i32 target_type,
                                 char *target_name, i32 fake_animation_id, i32 gizmo_output) {
    nuhspecial_s special;
    Ai447fb0Controller *controller = NULL;
    void *target = NULL;
    void *connection;
    GIZMO *gizmo;
    i32 direction;
    u8 index;

    memset(&special, 0, sizeof(special));
    if (system != NULL && from != NULL && to != NULL) {
        connection = AIPAthFindPathCnx((AISYS *)ai, (AIPATH *)path, from, to, &direction);
        if (connection != NULL) {
            switch (target_type) {
                case 0:
                    if (target_name != NULL) {
                        NuSpecialFind((NUGSCN *)ai->scene, &special, target_name, 1);
                    }
                    break;
                case 1:
                    target = CutScene_FindInst((cutsys_s *)WORLD->cutscene_sys, target_name);
                    break;
                case 2:
                    target = FUN_005cab70((Unk005cab70Obj *)WORLD, target_name);
                    break;
                case 11:
                    target = GizDigs_FindDig(WORLD, target_name);
                    break;
                case 3:
                    target = GizmoFindByName(WORLD->gizmo_sys, -1, target_name);
                    break;
                case 4:
                    gizmo = GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
                case 5:
                    if (fake_animation_id < 0 || fake_animation_id >= 1) {
                        return NULL;
                    }
                    break;
                case 6:
                    target = (void *)FlowBoxFindByName((struct GIZFLOW *)WORLD->giz_flow, target_name);
                    break;
                case 7:
                    gizmo = GizmoFindByName(WORLD->gizmo_sys, force_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
                case 8:
                    gizmo = GizmoFindByName(WORLD->gizmo_sys, obstacle_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
                case 9:
                    gizmo = GizmoFindByName(WORLD->gizmo_sys, zipup_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
                case 10:
                    gizmo = GizmoFindByName(WORLD->gizmo_sys, grapple_gizmotype_id, target_name);
                    if (gizmo != NULL) {
                        target = gizmo->object;
                    }
                    break;
            }
        }
        if (target != NULL || NuSpecialExistsFn(&special) != 0 || target_type == 5) {
            controller = (Ai447fb0Controller *)NuListGetHead(&system->available);
            if (controller != NULL) {
                NuListRemove((NuListHdrView *)&system->available.head, (NuListLnkView *)controller);
                NuListAppend((NuListHdrView *)&system->active.head, (NuListLnkView *)controller);
                for (index = 0; index < ai->path_sys->count; ++index) {
                    if (ai->path_sys->paths[index] == (void *)path) {
                        controller->path_index = index;
                        break;
                    }
                }
                controller->connection = connection;
                controller->direction = direction;
                controller->gizmo_output = gizmo_output;
                if (target != NULL) {
                    controller->target = target;
                } else if (NuSpecialExistsFn(&special) != 0) {
                    controller->special = special;
                } else {
                    controller->fake_animation_id = fake_animation_id;
                }
                controller->target_type = (u8)target_type;
            }
        }
    }
    return controller;
}

void *CutScene_FindInst(cutsys_s *system, char *name);
struct Unk005cab70Obj;
char *FUN_005cab70(Unk005cab70Obj *obj, const char *name);
struct GIZDIG_s;
GIZDIG_s *GizDigs_FindDig(WORLDINFO_s *world, char *name);
extern i32 grapple_gizmotype_id;
NULISTLNK *NuListGetHead(NULISTHDR *list);
struct NuListHdrView;
struct NuListLnkView;
extern "C" void NuListRemove(NuListHdrView *list, NuListLnkView *node);
extern "C" void NuListAppend(NuListHdrView *list, NuListLnkView *node);

extern "C" void AIPathCnxControllerDestroy(AI_CONTROL_SYSTEM *system, AI_CONTROL_SLOT *controller) {
    if (system != NULL && controller != NULL) {
        NuLinkedListRemove(&system->active, &controller->links);
        memset(controller, 0, sizeof(*controller));
        NuLinkedListAppend(&system->available, &controller->links);
    }
}
