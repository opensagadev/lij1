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

struct Packet_448f20;
f32 Condition_GlynTest(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_Debug(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char *str, void *data);
f32 Condition_Active(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GotGun(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_PrefersBrawling(void *system, void *process, Packet_448f20 *packet, char *name, void *argument);
f32 Condition_IsAlive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsAliveInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IsOnScreen(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsOnScreenInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OffScreenTimer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OffScreenTimerInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnObjectInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnSameObjectAsPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerOnObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerOnObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerLocatorRangeXZ(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Batman_Condition_LocatorRangeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnGround(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InMud(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerOnElephantInWater(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_RidingElephantInWaterInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BeenAlerted(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerOnGround(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_SpawnCount(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BehindCamera(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_LocatorOnScreen(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_LocatorOnScreenInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_Blocking(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BeenHit(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BeenHitInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BeenHitByBatarang(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BeenHitByBatarangInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BeenHitByWhip(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BeenHitByWhipInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_HoverPhase(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HitPoints(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_HitPointsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnDynamicGrapple(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnDynamicGrappleInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnGrapple(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnGrappleInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_XPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_XYZPosInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_YPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ZPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerXPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerYPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerZPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CollidingWithOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CollidingWithObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Colliding(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ObstacleAtStart(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ObstacleInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ObstacleAtEnd(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ObstaclePlaying(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ObstaclePlayingInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
void *Condition_GizSpecialInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ObstacleLockedOpen(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ObstacleOpenedByPlayerInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ObstacleLockedShut(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ForceAtStart(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ForceInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ForceAtEnd(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ObstacleOpenedByPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ObstacleOpenedByEitherPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NearestPartyRangeToOrigin(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_AnimationFinished(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AnimationFinishedInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_EitherPlayerPullingLever(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerUsingPanel(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerUsingTechno(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerWearingHelmet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PartyUnderCover(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NumBaddiesThatCanSeePlayers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerUsingForce(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_UsingForceInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_EitherPlayerUsingForce(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_UsingForce(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OnForcePlatform(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnForcePlatformInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerOnForcePlatform(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerOnForcePlatform(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ForceBeingUsed(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ForcePushing(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ForcePushingInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_TurretAlive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_TurretAliveInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerDeflectingPart(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ForceComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ForceCompleteInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ForceFinished(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_BuildItComplete(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
void *Condition_BuildItCompleteInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_DigComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_DigCompleteInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BlowupBlownup(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BlowupInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BlowupBeenPickedUp(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BlowupBeenPickedUpInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IAmA(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IAmAInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OpponentIsA(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OpponentIsAInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OpponentIsAThreat(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentJustPickedUpWeapon(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BeenHitBy(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
i32 Condition_BeenHitByInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IAmAGoody(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmABaddy(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmANeutral(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmAGoodieBaddie(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmAPartyCharacter(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerIs(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_EitherPlayerIsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_Player1Is(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Player2Is(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IsSetAlive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsSetAliveInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_NumInSetAlive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Context(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InContext(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
i32 Condition_InContextInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_EitherPlayerInContext(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentContext(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InLayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
i32 Condition_InLayerInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OpponentInLayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Player2Active(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_NumBaddies(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
void *Condition_NumBaddiesInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
extern "C" f32 Condition_NumForceObjects(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_NumForceObjectsInit(AISYS *system, char *name, AISCRIPT *unused2);
extern "C" f32 Condition_BeenToLevel(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_BeenToLevelInit(AISYS *system, char *name, AISCRIPT *script);
extern "C" f32 Condition_LastLevel(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_LastLevelInit(AISYS *system, char *name, AISCRIPT *unused2);
extern "C" f32 Condition_Message(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_MessageInit(AISYS *system, char *name, AISCRIPT *script);
f32 Condition_ScriptParam(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_ScriptParamInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CutSceneStarted(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CutSceneStartedInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CutSceneFinished(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CutSceneFinishedInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CutSceneExists(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CutSceneExistsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerInSock(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_PlayerInSockInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CutScenePlaying(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CutScenePlayingInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_RigidAnimFrame(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_RigidAnimFrameInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_SockDistanceToPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_SockDistanceToOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_SockXDistanceToPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PlayerDistanceAlongSock(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_FurthestPlayerDistanceAlongSock(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_FinishedSpline(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CurrentHintId(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HintAvailable(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_HintAvailableInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_HintComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_Freeplay(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" f32 Condition_Indy(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
f32 Condition_MissionMode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_MissionWon(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ChallengeMode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PSP(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_AIOverrideControl(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AIOverrideControlInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BoltsDontGetDeflectedBack(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CheatProgress(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BigJumpComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_RespawnLocatorIs(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_RespawnLocatorIsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
extern "C" f32 Condition_InMiniCut(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
f32 Condition_MaulShouldRunAway(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_DropBackInTimer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HelpWithTriggers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HelpWithCarry(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerPushingSpinner(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" void *Condition_EitherPlayerPushingSpinnerInit(AISYS *system, char *name, AISCRIPT *script);
f32 Condition_CharacterRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CharacterRangeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_BeenSpawned(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_LastAttackerRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_LastAttackerIsActivePlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_PartyContainsDroids(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CannotReachDestination(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_TakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_TakenOverInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerTakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EitherPlayerTakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BeenTakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_BeenTakenOverInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_OnSpeederBike(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_OnSpeederBikeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_UnderPlayerControl(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_UnderPlayerControlInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CharacterExists(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CharacterExistsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_CharacterTypeExists(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CharacterTypeExistsInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_GotLocatorInSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_GotLocatorInSetInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_LocatorIsFirstInSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GotOpponentLOS(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_EmptyTakeOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HasTakeOverTarget(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_TakeOverRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_TakeOverTargetInTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_TakeOverTargetInTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_EitherPlayerInMyTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GotVictim(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IsVisible(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsVisibleInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_MySet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ScreenWipe(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IAmPlayer2(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_HeadTurnRestricted(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ShopActive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_Side(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
i32 Condition_SideInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_NearestPartyRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NearestPartyXZRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentToPlayerRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentPathPosRange(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OpponentRangeY(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GizmoOutput0(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_GizmoOutputInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_GizmoOutput1(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_GizmoOutput2(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_GizmoOutput3(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" f32 Condition_GizmoVisibility(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_GizmoVisibilityInit(AISYS *system, char *name, AISCRIPT *script);
extern "C" f32 Condition_AngleAboutMyLocatorToPlayer(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *packet, char *unused3,
                                                     void *argument);
extern "C" void *Condition_AngleAboutMyLocatorToPlayerInit(AISYS *unused0, char *name, AISCRIPT *unused2);
extern "C" f32 Condition_AnimSpeedMul(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" f32 Condition_PickupBeenTurnedOn(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_PickupBeenTurnedOnInit(AISYS *system, char *name, AISCRIPT *script);
extern "C" f32 Condition_FlowBoxComplete(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
extern "C" void *Condition_FlowBoxCompleteInit(AISYS *system, char *name, AISCRIPT *script);
f32 Condition_CanHearRadio(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_BeingTowed(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
extern "C" f32 Condition_MusicOn(void *system, void *process, void *packet, char *name, void *argument);
extern "C" f32 Condition_CharacterLoaded(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument);
void *Condition_CharacterLoadedInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_AreaComplete(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AreaCompleteInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_ShouldAttackOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InSwamp(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InSameTriggerAreaAsNearestPlayer(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NetworkGameOnGoing(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_InHubArea(struct AISYS_s *, void *, struct AIPACKET_s *, char *, i32);
void *Condition_InHubAreaInit(struct AISYS *, char *, struct AISCRIPT *);
f32 Condition_BandDoor(struct AISYS_s *, void *, struct AIPACKET_s *, char *, i32);
i32 FUN_004a50e0(char *, char *);
f32 Condition_EitherPlayerSuperCarrying(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_EitherPlayerSuperCarryingInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IsContextAnimationFinished(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ContextAnimationFrame(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_OnRideObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_AnyPartyOnRideObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_NumberOfActiveSwords(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_MonkeyHasBanana(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_IsCarryingPlayerItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_IsCarryingPlayerItemInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 FUN_0044e040(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_AnyPartyInTriggerArea(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_AnyPartyInTriggerAreaInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_IAmWoozy(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_ImAGirl(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
f32 Condition_CanGetToNode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);
void *Condition_CanGetToNodeInit(struct AISYS_s *, char *, struct AISCRIPT_s *);
f32 Condition_PlayerCanGetToNode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char *, void *);

AICONDITIONENTRY_s g_unk0090d6b8[203] = {
    {"GlynTest", (void *)Condition_GlynTest},
    {"Debug", (void *)Condition_Debug},
    {"Active", (void *)Condition_Active},
    {"GotGun", (void *)Condition_GotGun},
    {"PrefersBrawling", (void *)Condition_PrefersBrawling},
    {"IsAlive", (void *)Condition_IsAlive, (void *)Condition_IsAliveInit},
    {"IsOnScreen", (void *)Condition_IsOnScreen, (void *)Condition_IsOnScreenInit},
    {"OffScreenTimer", (void *)Condition_OffScreenTimer, (void *)Condition_OffScreenTimerInit},
    {"OnObject", (void *)Condition_OnObject, (void *)Condition_OnObjectInit},
    {"OnSameObjectAsPlayer", (void *)Condition_OnSameObjectAsPlayer},
    {"PlayerOnObject", (void *)Condition_PlayerOnObject, (void *)Condition_OnObjectInit},
    {"EitherPlayerOnObject", (void *)Condition_EitherPlayerOnObject, (void *)Condition_OnObjectInit},
    {"EitherPlayerLocatorRangeXZ", (void *)Condition_EitherPlayerLocatorRangeXZ, (void *)Batman_Condition_LocatorRangeInit},
    {"OnGround", (void *)Condition_OnGround},
    {"InMud", (void *)Condition_InMud},
    {"RidingElephantInWater", (void *)Condition_PlayerOnElephantInWater, (void *)Condition_RidingElephantInWaterInit},
    {"BeenAlerted", (void *)Condition_BeenAlerted},
    {"PlayerOnGround", (void *)Condition_PlayerOnGround},
    {"SpawnCount", (void *)Condition_SpawnCount},
    {"BehindCamera", (void *)Condition_BehindCamera},
    {"LocatorOnScreen", (void *)Condition_LocatorOnScreen, (void *)Condition_LocatorOnScreenInit},
    {"Blocking", (void *)Condition_Blocking},
    {"BeenHit", (void *)Condition_BeenHit, (void *)Condition_BeenHitInit},
    {"BeenHitByBatarang", (void *)Condition_BeenHitByBatarang, (void *)Condition_BeenHitByBatarangInit},
    {"BeenHitByWhip", (void *)Condition_BeenHitByWhip, (void *)Condition_BeenHitByWhipInit},
    {"HoverPhase", (void *)Condition_HoverPhase},
    {"HitPoints", (void *)Condition_HitPoints, (void *)Condition_HitPointsInit},
    {"OnDynamicGrapple", (void *)Condition_OnDynamicGrapple, (void *)Condition_OnDynamicGrappleInit},
    {"OnGrapple", (void *)Condition_OnGrapple, (void *)Condition_OnGrappleInit},
    {"XPos", (void *)Condition_XPos, (void *)Condition_XYZPosInit},
    {"YPos", (void *)Condition_YPos, (void *)Condition_XYZPosInit},
    {"ZPos", (void *)Condition_ZPos, (void *)Condition_XYZPosInit},
    {"PlayerXPos", (void *)Condition_PlayerXPos},
    {"PlayerYPos", (void *)Condition_PlayerYPos},
    {"PlayerZPos", (void *)Condition_PlayerZPos},
    {"CollidingWithOpponent", (void *)Condition_CollidingWithOpponent},
    {"CollidingWithObject", (void *)Condition_CollidingWithObject},
    {"Colliding", (void *)Condition_Colliding},
    {"ObstacleAtStart", (void *)Condition_ObstacleAtStart, (void *)Condition_ObstacleInit},
    {"ObstacleAtEnd", (void *)Condition_ObstacleAtEnd, (void *)Condition_ObstacleInit},
    {"ObstaclePlaying", (void *)Condition_ObstaclePlaying, (void *)Condition_ObstaclePlayingInit},
    {"SpecialAtStart", (void *)Condition_ObstacleAtStart, (void *)Condition_GizSpecialInit},
    {"SpecialAtEnd", (void *)Condition_ObstacleAtEnd, (void *)Condition_GizSpecialInit},
    {"ObstacleLockedOpen", (void *)Condition_ObstacleLockedOpen, (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ObstacleLockedShut", (void *)Condition_ObstacleLockedShut, (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ForceAtStart", (void *)Condition_ForceAtStart, (void *)Condition_ForceInit},
    {"ForceAtEnd", (void *)Condition_ForceAtEnd, (void *)Condition_ForceInit},
    {"ObstacleOpenedByPlayer", (void *)Condition_ObstacleOpenedByPlayer, (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ObstacleOpenedByEitherPlayer", (void *)Condition_ObstacleOpenedByEitherPlayer, (void *)Condition_ObstacleOpenedByPlayerInit},
    {"NearestPartyRangeToOrigin", (void *)Condition_NearestPartyRangeToOrigin},
    {"AnimationFinished", (void *)Condition_AnimationFinished, (void *)Condition_AnimationFinishedInit},
    {"EitherPlayerPullingLever", (void *)Condition_EitherPlayerPullingLever},
    {"EitherPlayerUsingPanel", (void *)Condition_EitherPlayerUsingPanel},
    {"EitherPlayerUsingTechno", (void *)Condition_EitherPlayerUsingTechno},
    {"EitherPlayerWearingHelmet", (void *)Condition_EitherPlayerWearingHelmet},
    {"PartyUnderCover", (void *)Condition_PartyUnderCover},
    {"NumBaddiesThatCanSeePlayers", (void *)Condition_NumBaddiesThatCanSeePlayers},
    {"PlayerUsingForce", (void *)Condition_PlayerUsingForce, (void *)Condition_UsingForceInit},
    {"EitherPlayerUsingForce", (void *)Condition_EitherPlayerUsingForce, (void *)Condition_UsingForceInit},
    {"UsingForce", (void *)Condition_UsingForce, (void *)Condition_UsingForceInit},
    {"OnForcePlatform", (void *)Condition_OnForcePlatform, (void *)Condition_OnForcePlatformInit},
    {"PlayerOnForcePlatform", (void *)Condition_PlayerOnForcePlatform, (void *)Condition_OnForcePlatformInit},
    {"EitherPlayerOnForcePlatform", (void *)Condition_EitherPlayerOnForcePlatform, (void *)Condition_OnForcePlatformInit},
    {"ForceBeingUsed", (void *)Condition_ForceBeingUsed, (void *)Condition_UsingForceInit},
    {"ForcePushing", (void *)Condition_ForcePushing, (void *)Condition_ForcePushingInit},
    {"TurretAlive", (void *)Condition_TurretAlive, (void *)Condition_TurretAliveInit},
    {"PlayerDeflectingPart", (void *)Condition_PlayerDeflectingPart},
    {"ForceComplete", (void *)Condition_ForceComplete, (void *)Condition_ForceCompleteInit},
    {"ForceFinished", (void *)Condition_ForceFinished, (void *)Condition_ForceCompleteInit},
    {"BuildItComplete", (void *)Condition_BuildItComplete, (void *)Condition_BuildItCompleteInit},
    {"DigComplete", (void *)Condition_DigComplete, (void *)Condition_DigCompleteInit},
    {"BlowupBlownup", (void *)Condition_BlowupBlownup, (void *)Condition_BlowupInit},
    {"BlowupBeenPickedUp", (void *)Condition_BlowupBeenPickedUp, (void *)Condition_BlowupBeenPickedUpInit},
    {"IAmA", (void *)Condition_IAmA, (void *)Condition_IAmAInit},
    {"OpponentIsA", (void *)Condition_OpponentIsA, (void *)Condition_OpponentIsAInit},
    {"OpponentIsAThreat", (void *)Condition_OpponentIsAThreat},
    {"OpponentJustPickedUpWeapon", (void *)Condition_OpponentJustPickedUpWeapon},
    {"BeenHitBy", (void *)Condition_BeenHitBy, (void *)Condition_BeenHitByInit},
    {"IAmAGoody", (void *)Condition_IAmAGoody},
    {"IAmABaddy", (void *)Condition_IAmABaddy},
    {"IAmANeutral", (void *)Condition_IAmANeutral},
    {"IAmAGoodyBaddy", (void *)Condition_IAmAGoodieBaddie},
    {"IAmAPartyCharacter", (void *)Condition_IAmAPartyCharacter},
    {"EitherPlayerIs", (void *)Condition_EitherPlayerIs, (void *)Condition_EitherPlayerIsInit},
    {"Player1Is", (void *)Condition_Player1Is, (void *)Condition_EitherPlayerIsInit},
    {"Player2Is", (void *)Condition_Player2Is, (void *)Condition_EitherPlayerIsInit},
    {"IsSetAlive", (void *)Condition_IsSetAlive, (void *)Condition_IsSetAliveInit},
    {"NumInSetAlive", (void *)Condition_NumInSetAlive, (void *)Condition_IsSetAliveInit},
    {"Context", (void *)Condition_Context},
    {"InContext", (void *)Condition_InContext, (void *)Condition_InContextInit},
    {"EitherPlayerInContext", (void *)Condition_EitherPlayerInContext, (void *)Condition_InContextInit},
    {"OpponentContext", (void *)Condition_OpponentContext, (void *)Condition_InContextInit},
    {"InLayer", (void *)Condition_InLayer, (void *)Condition_InLayerInit},
    {"OpponentInLayer", (void *)Condition_OpponentInLayer, (void *)Condition_InLayerInit},
    {"Player2Active", (void *)Condition_Player2Active},
    {"NumBaddies", (void *)Condition_NumBaddies, (void *)Condition_NumBaddiesInit},
    {"NumForceObjects", (void *)Condition_NumForceObjects, (void *)Condition_NumForceObjectsInit},
    {"BeenToLevel", (void *)Condition_BeenToLevel, (void *)Condition_BeenToLevelInit},
    {"LastLevel", (void *)Condition_LastLevel, (void *)Condition_LastLevelInit},
    {"Message", (void *)Condition_Message, (void *)Condition_MessageInit},
    {"ScriptParam", (void *)Condition_ScriptParam, (void *)Condition_ScriptParamInit},
    {"CutSceneStarted", (void *)Condition_CutSceneStarted, (void *)Condition_CutSceneStartedInit},
    {"CutSceneFinished", (void *)Condition_CutSceneFinished, (void *)Condition_CutSceneFinishedInit},
    {"CutSceneExists", (void *)Condition_CutSceneExists, (void *)Condition_CutSceneExistsInit},
    {"PlayerInSock", (void *)Condition_PlayerInSock, (void *)Condition_PlayerInSockInit},
    {"CutScenePlaying", (void *)Condition_CutScenePlaying, (void *)Condition_CutScenePlayingInit},
    {"RigidAnimFrame", (void *)Condition_RigidAnimFrame, (void *)Condition_RigidAnimFrameInit},
    {"SockDistanceToPlayer", (void *)Condition_SockDistanceToPlayer},
    {"SockDistanceToOpponent", (void *)Condition_SockDistanceToOpponent},
    {"SockXDistanceToPlayer", (void *)Condition_SockXDistanceToPlayer},
    {"PlayerDistanceAlongSock", (void *)Condition_PlayerDistanceAlongSock},
    {"FurthestPlayerDistanceAlongSock", (void *)Condition_FurthestPlayerDistanceAlongSock},
    {"FinishedSpline", (void *)Condition_FinishedSpline},
    {"CurrentHintId", (void *)Condition_CurrentHintId},
    {"HintAvailable", (void *)Condition_HintAvailable, (void *)Condition_HintAvailableInit},
    {"HintComplete", (void *)Condition_HintComplete, (void *)Condition_HintAvailableInit},
    {"Freeplay", (void *)Condition_Freeplay},
    {"Indy", (void *)Condition_Indy},
    {"MissionMode", (void *)Condition_MissionMode},
    {"MissionWon", (void *)Condition_MissionWon},
    {"ChallengeMode", (void *)Condition_ChallengeMode},
    {"PSP", (void *)Condition_PSP},
    {"AIOverrideControl", (void *)Condition_AIOverrideControl, (void *)Condition_AIOverrideControlInit},
    {"BoltsDontGetDeflectedBack", (void *)Condition_BoltsDontGetDeflectedBack},
    {"CheatProgress", (void *)Condition_CheatProgress},
    {"BigJumpComplete", (void *)Condition_BigJumpComplete},
    {"RespawnLocatorIs", (void *)Condition_RespawnLocatorIs, (void *)Condition_RespawnLocatorIsInit},
    {"InMiniCut", (void *)Condition_InMiniCut},
    {"MaulShouldRunAway", (void *)Condition_MaulShouldRunAway},
    {"DropBackInTimer", (void *)Condition_DropBackInTimer},
    {"HelpWithTriggers", (void *)Condition_HelpWithTriggers},
    {"HelpWithCarry", (void *)Condition_HelpWithCarry},
    {"EitherPlayerPushingSpinner", (void *)Condition_EitherPlayerPushingSpinner, (void *)Condition_EitherPlayerPushingSpinnerInit},
    {"CharacterRange", (void *)Condition_CharacterRange, (void *)Condition_CharacterRangeInit},
    {"BeenSpawned", (void *)Condition_BeenSpawned},
    {"LastAttackerRange", (void *)Condition_LastAttackerRange},
    {"LastAttackerIsActivePlayer", (void *)Condition_LastAttackerIsActivePlayer},
    {"PartyContainsDroids", (void *)Condition_PartyContainsDroids},
    {"CannotReachDestination", (void *)Condition_CannotReachDestination},
    {"TakenOver", (void *)Condition_TakenOver, (void *)Condition_TakenOverInit},
    {"PlayerTakenOver", (void *)Condition_PlayerTakenOver},
    {"EitherPlayerTakenOver", (void *)Condition_EitherPlayerTakenOver},
    {"BeenTakenOver", (void *)Condition_BeenTakenOver, (void *)Condition_BeenTakenOverInit},
    {"OnSpeederBike", (void *)Condition_OnSpeederBike, (void *)Condition_OnSpeederBikeInit},
    {"UnderPlayerControl", (void *)Condition_UnderPlayerControl, (void *)Condition_UnderPlayerControlInit},
    {"CharacterExists", (void *)Condition_CharacterExists, (void *)Condition_CharacterExistsInit},
    {"CharacterTypeExists", (void *)Condition_CharacterTypeExists, (void *)Condition_CharacterTypeExistsInit},
    {"GotLocatorInSet", (void *)Condition_GotLocatorInSet, (void *)Condition_GotLocatorInSetInit},
    {"LocatorIsFirstInSet", (void *)Condition_LocatorIsFirstInSet},
    {"GotOpponentLOS", (void *)Condition_GotOpponentLOS},
    {"EmptyTakeOver", (void *)Condition_EmptyTakeOver},
    {"HasTakeOverTarget", (void *)Condition_HasTakeOverTarget},
    {"TakeOverRange", (void *)Condition_TakeOverRange},
    {"TakeOverTargetInTriggerArea", (void *)Condition_TakeOverTargetInTriggerArea, (void *)Condition_TakeOverTargetInTriggerAreaInit},
    {"EitherPlayerInMyTriggerArea", (void *)Condition_EitherPlayerInMyTriggerArea},
    {"GotVictim", (void *)Condition_GotVictim},
    {"IsVisible", (void *)Condition_IsVisible, (void *)Condition_IsVisibleInit},
    {"MySet", (void *)Condition_MySet},
    {"ScreenWipe", (void *)Condition_ScreenWipe},
    {"IAmPlayer2", (void *)Condition_IAmPlayer2},
    {"HeadTurnRestricted", (void *)Condition_HeadTurnRestricted},
    {"ShopActive", (void *)Condition_ShopActive},
    {"Side", (void *)Condition_Side, (void *)Condition_SideInit},
    {"NearestPartyRange", (void *)Condition_NearestPartyRange},
    {"NearestPartyXZRange", (void *)Condition_NearestPartyXZRange},
    {"OpponentToPlayerRange", (void *)Condition_OpponentToPlayerRange},
    {"OpponentPathPosRange", (void *)Condition_OpponentPathPosRange},
    {"OpponentRangeY", (void *)Condition_OpponentRangeY},
    {"GizmoOutput0", (void *)Condition_GizmoOutput0, (void *)Condition_GizmoOutputInit},
    {"GizmoOutput1", (void *)Condition_GizmoOutput1, (void *)Condition_GizmoOutputInit},
    {"GizmoOutput2", (void *)Condition_GizmoOutput2, (void *)Condition_GizmoOutputInit},
    {"GizmoOutput3", (void *)Condition_GizmoOutput3, (void *)Condition_GizmoOutputInit},
    {"GizmoVisibility", (void *)Condition_GizmoVisibility, (void *)Condition_GizmoVisibilityInit},
    {"AngleAboutMyLocatorToPlayer", (void *)Condition_AngleAboutMyLocatorToPlayer, (void *)Condition_AngleAboutMyLocatorToPlayerInit},
    {"AnimSpeedMul", (void *)Condition_AnimSpeedMul},
    {"PickupBeenTurnedOn", (void *)Condition_PickupBeenTurnedOn, (void *)Condition_PickupBeenTurnedOnInit},
    {"FlowBoxComplete", (void *)Condition_FlowBoxComplete, (void *)Condition_FlowBoxCompleteInit},
    {"CanHearRadio", (void *)Condition_CanHearRadio},
    {"BeingTowed", (void *)Condition_BeingTowed},
    {"MusicOn", (void *)Condition_MusicOn},
    {"CharacterLoaded", (void *)Condition_CharacterLoaded, (void *)Condition_CharacterLoadedInit},
    {"AreaComplete", (void *)Condition_AreaComplete, (void *)Condition_AreaCompleteInit},
    {"ShouldAttackOpponent", (void *)Condition_ShouldAttackOpponent},
    {"InSwamp", (void *)Condition_InSwamp},
    {"InSameTriggerAreaAsNearestPlayer", (void *)Condition_InSameTriggerAreaAsNearestPlayer},
    {"NetworkGameOnGoing", (void *)Condition_NetworkGameOnGoing},
    {"InHubArea", (void *)Condition_InHubArea, (void *)Condition_InHubAreaInit},
    {"INDY_InHubArea", (void *)Condition_BandDoor, (void *)FUN_004a50e0},
    {"EitherPlayerSuperCarrying", (void *)Condition_EitherPlayerSuperCarrying, (void *)Condition_EitherPlayerSuperCarryingInit},
    {"IsContextAnimationFinished", (void *)Condition_IsContextAnimationFinished},
    {"ContextAnimationFrame", (void *)Condition_ContextAnimationFrame},
    {"OnRideObject", (void *)Condition_OnRideObject},
    {"AnyPartyOnRideObject", (void *)Condition_AnyPartyOnRideObject},
    {"NumberOfActiveSwords", (void *)Condition_NumberOfActiveSwords},
    {"MonkeyHasBanana", (void *)Condition_MonkeyHasBanana},
    {"IsCarryingPlayerItem", (void *)Condition_IsCarryingPlayerItem, (void *)Condition_IsCarryingPlayerItemInit},
    {"MonkeyBeenUsed", (void *)FUN_0044e040},
    {"AnyPartyInTriggerArea", (void *)Condition_AnyPartyInTriggerArea, (void *)Condition_AnyPartyInTriggerAreaInit},
    {"IAmWoozy", (void *)Condition_IAmWoozy},
    {"ImAGirl", (void *)Condition_ImAGirl},
    {"CanGetToNode", (void *)Condition_CanGetToNode, (void *)Condition_CanGetToNodeInit},
    {"PlayerCanGetToNode", (void *)Condition_PlayerCanGetToNode, (void *)Condition_CanGetToNodeInit},
    {0}};

extern "C" i32 Action_Activate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_DeActivate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_GoToLevelPath(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetPath(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                              f32 param_6);
i32 Action_GoToOriginalPath(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SnapToLocator(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                    f32 dt);
i32 Batman_Action_SetLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SetLocatorSet(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SnapToOrigin(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
extern "C" i32 Action_BigJumpToLocator(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                       f32 param_6);
extern "C" i32 Action_BigJump(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetDoomedEscapeLocator(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                             i32 first_time, f32 elapsed);
extern "C" i32 Action_SnapToPosition(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SnapToSockPosition(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_ContextSetAnimation(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                          f32 time);
extern "C" i32 Action_AnimTimeRandom(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 delta);
extern "C" i32 Action_CanOpenDoors(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanShootOffScreen(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                        i32 first_time, f32 elapsed);
extern "C" i32 Action_KeepWeaponOut(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SnapWeaponOut(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
i32 Action_ResetContext(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_PrefersPlayers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetBoltsDontGetDeflectedBack(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CanShootObstructions(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_UseBigJumpToJump(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SetTaggable(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                  f32 delta);
extern "C" i32 Action_CatchUpForbidden(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CannotDropIn(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanAttack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_NotWithParty(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_TakeDamage(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                 f32 dt);
extern "C" i32 Action_TagCharacter(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                   f32 delta);
extern "C" i32 Action_CanHitForceObjects(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                         f32 param_6);
extern "C" i32 Action_AlwaysBackFlip(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_PlayerSpeederHack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetAnimSpeedMul(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                      i32 first_time, f32 elapsed);
extern "C" i32 Action_SetSide(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                              f32 param_6);
extern "C" i32 Action_SetStateArea(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                   f32 dt);
extern "C" i32 Action_SetOpponent(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_AttackOpponent(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_EngageOpponent(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                     f32 param_6);
extern "C" i32 Action_ShootAtOpponent(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6);
extern "C" i32 Action_EngageObject(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
i32 Action_GrabVictim(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_EatVictim(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ReleaseVictim(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_CanDefend(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_DontAimAt(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanUseWeapon(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetBoss(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_UpdateSockPos(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_UseForce(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 count, i32 first, f32 dt);
extern "C" i32 Action_TriggerBlowUp(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6);
extern "C" i32 Action_ForcePush(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_DeflectPlayersPart(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_Kill(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_Explode(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetScriptState(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetAIOverrideControl(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                           i32 first_time, f32 elapsed);
extern "C" i32 Action_SetLastSafePathPos(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_SetDontMove(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_DontSetStoppedFlag(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_PressSpecialButton(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_PressTagButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_PressActionButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_UseWeapon(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_SetIgnorePlayerItemsTargetting(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc,
                                                     i32 flags, f32 time);
extern "C" i32 Action_SetInvulnerable(struct AISYS *sys_, struct AISCRIPTPROCESS *process_, struct AIPACKET *packet_, char **args, i32 argc,
                                      i32 flags, f32 time);
extern "C" i32 Action_GameDontPush(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
extern "C" i32 Action_DontAvoidCharacter(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_PressJumpButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
i32 Action_AddToSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetSpline(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetControlSystem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetZeroAcceleration(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_FollowDirection(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                      f32 elapsed);
i32 Action_BreakFormation(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_FormationMove(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
void FUN_0046b140(void);
extern "C" i32 Action_SelectRandomSpline(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_CreateSplineCreatures(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                            f32 time);
extern "C" i32 Action_Launch(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                             f32 elapsed);
extern "C" i32 Action_SetCurrentSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                      i32 first_time, f32 elapsed);
extern "C" i32 Action_SetRunSpeed(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                  i32 first_time, f32 elapsed);
extern "C" i32 Action_SetWalkSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params, i32 first_time,
                                   f32 elapsed);
extern "C" i32 Action_SetHitPoints(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                   f32 dt);
extern "C" i32 Action_SetShieldHitPoints(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_SetMessage(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *unused2, char **params, i32 count, i32 first_time,
                                 f32 unused6);
i32 Action_CopyMessage(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetScriptParam(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AddPart(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AddPartDebris(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AddExplosion(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_LaunchGuidedMissile(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SetHoverPhase(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6);
extern "C" i32 Action_UseCurrentSpeed(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                      i32 first_time, f32 elapsed);
extern "C" i32 Action_SetMaxMovementRange(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                          i32 first_time, f32 elapsed);
extern "C" i32 Action_SetDefaultMovementRange(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                              i32 first_time, f32 elapsed);
extern "C" i32 Action_SetGravityHeight(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_ApplyGravity(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_ConveyorOverride(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_IgnoreShoveSystem(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CannotBeSeen(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CannotBeForcedBack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_CanTurn(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_NoIdleSpeed(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                  f32 param_6);
i32 Action_SetVisibility(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SpecialObjSetPos(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_EnableSock(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                 f32 param_6);
extern "C" i32 Action_AddDebris(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                f32 param_6);
extern "C" i32 Action_JudderGameCamera(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                       f32 param_6);
i32 Action_CameraShake(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_ResetGameCamera(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6);
extern "C" i32 Action_PlayCutScene(AISYS *unused0, AISCRIPTPROCESS *unused1, AIPACKET *unused2, char **params, i32 param_count,
                                   i32 first_time, f32 unused6);
extern "C" i32 Action_SetLevelPath(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
extern "C" i32 Action_ImmuneToKillTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                          f32 time);
extern "C" i32 Action_ImmuneToBolts(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_Respawnable(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                  f32 param_6);
extern "C" i32 Action_SetPathCnxFlag(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                     i32 first_time, f32 param_6);
extern "C" i32 Action_SetHint(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                              f32 param_6);
extern "C" i32 Action_SetHintComplete(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6);
extern "C" i32 Action_CancelHint(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                 f32 param_6);
i32 Action_CnxController(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CnxHelper(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_PlaySfx(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                              f32 delta_time);
void FUN_004608d0(void);
extern "C" i32 Action_DontRaycastLOS(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                     f32 param_6);
extern "C" i32 Action_SetForceBack(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6);
i32 Action_FaceCamera(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_FaceCharacter(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SpinOnSpot(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_FollowCharacter(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                      f32 elapsed);
i32 Action_GameFollowPlayer(struct AISYS_s *, struct AISCRIPTPROCESS *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_MoveForward(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetFormationCommander(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_RemoveThrownForceObjects(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_AlwaysTriggerObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                            f32 time);
extern "C" i32 Action_CanTriggerObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_StopObstacleLooping(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                          f32 time);
extern "C" i32 Action_PlayGizObstacle(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_PlayGizSpecial(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                     f32 param_6);
extern "C" i32 Action_SetObstacleToEnd(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                       f32 param_6);
extern "C" i32 Action_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, i32 argc, i32 flags,
                                       f32 time);
i32 FUN_00463400(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *);
extern "C" i32 Action_UseTriggerSet(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                    f32 elapsed);
i32 Action_PullLever(struct AISYS_s *, struct AISCRIPTPROCESS *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_UsePanel(struct AISYS_s *, struct AISCRIPTPROCESS *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_UseTechno(struct AISYS_s *, struct AISCRIPTPROCESS *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_UseGrapple(struct AISYS_s *, struct AISCRIPTPROCESS *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_PickUpItem(struct AISYS_s *, struct AISCRIPTPROCESS *, struct AIPACKET_s *, char **, i32, i32, f32);
void FUN_00464390(void);
i32 Action_ReleaseLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AssignLocatorInSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GetLocatorFromSet(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_MoveAwayFromLastAttacker(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                               i32 first_time, f32 elapsed);
i32 Action_ProbeDroid(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_AlertCreatures(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 delta);
extern "C" i32 Action_SetLastAttacker(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_LinkTurretToController(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                             i32 first_time, f32 elapsed);
extern "C" i32 Action_TakeOver(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_ReleaseTakeOver(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                      f32 param_6);
extern "C" i32 Action_RegisterTakeOverObject(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                             i32 first_time, f32 delta);
i32 Action_SetTakeOverTarget(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_ClearTakeOverTarget(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                          i32 first_time, f32 elapsed);
extern "C" i32 Action_AddGameMsgCount(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                      i32 first_time, f32 unused6);
i32 Action_AddMiscPickups(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_CanBeCarried(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanBeTargettedByCable(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                            f32 time);
extern "C" i32 Action_IgnoreLastSafePathPos(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                            i32 first_time, f32 elapsed);
extern "C" i32 Action_AwkwardShapeOverride(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                           f32 time);
extern "C" i32 Action_IgnoreSlideTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
extern "C" i32 Action_SplineFollowTerrain(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                          f32 time);
extern "C" i32 Action_SetLayer(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 count, i32 first_time,
                               f32 delta_time);
extern "C" i32 Action_CreateRider(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                  f32 dt);
extern "C" i32 Action_AddTorpedoPacket(AISYS *unused0, AISCRIPTPROCESS *unused1, AIPACKET *packet, char **params, i32 param_count,
                                       i32 first_time, f32 unused6);
extern "C" i32 Action_ThrowDetonator(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 elapsed);
extern "C" i32 Action_SetScaleOverride(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params,
                                       i32 first_time, f32 elapsed);
extern "C" i32 Action_DisableNarrowSocks(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed);
extern "C" i32 Action_UseTimeBasedUpdate(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                         f32 time);
i32 Action_ForceLightning(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_WalkBackwards(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6);
extern "C" i32 Action_AddScriptProcessor(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                         i32 first_time, f32 elapsed);
i32 Action_SetUseOneAtOnce(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetAO_MaxAttackers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetAO_AttackersPerRow(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetAO_RowDist(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetAO_InitRowDist(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_SetTechnoComplete(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count,
                                        i32 first_time, f32 elapsed);
extern "C" i32 Action_LetGoOfBalloon(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                     f32 elapsed);
extern "C" i32 Action_DrawBossHitPoints(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CompleteLevel(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_GoToNewLevel(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
i32 Action_CircleLocator(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GizmoActivate(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GizmoSetVisibility(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_TurnOnPickup(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_OnlyActiveWhenTakenOver(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_IgnoreTriggerSet(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
extern "C" i32 Action_CanCollideWithObjects(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                            f32 time);
extern "C" i32 Action_SetShootOpponents(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time);
i32 Action_PartyCanBeUnderCover(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_IgnoreTurnAroundSpline(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CanMoveWhenDeactivated(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ProcessScriptWhenDeactivated(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_DontAttack(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CanPullLevers(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_DontTargetOthersOpponent(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                               f32 time);
i32 Action_AttachToDynamicGrapple(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetDeflectBolts(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AddItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_TagHint(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_StunOpponent(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_MoveNode(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetCanBeMindControlled(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ThrowItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetGenericGoon(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_DropCurrentItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetWoozy(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ForceDropSuperCarryItems(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
extern "C" i32 Action_AIScriptAnimContextReset(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags,
                                               f32 time);
i32 Action_CreateRailCreature(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_ResetContextAIAnimation(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_BlowupSuperCarryItem(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetCapability(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_CanUseSupercarry(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_IgnorePhobia(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 FUN_0046a690(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetFlockAntinodeActive(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_AttachNodeToPlatform(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_PlayerItemIgnoreLOS(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_NoFightingZone(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetHeadlights(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 FUN_0046aa80(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_SetDontDrawNumFrames(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_DisableWhip(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
void FUN_00461e00(void);
i32 Action_PlayOverlay(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GetOutRideObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);
i32 Action_GetInRideObject(struct AISYS_s *, struct AISCRIPTPROCESS_s *, struct AIPACKET_s *, char **, i32, i32, f32);

AIACTIONENTRY_s g_unk0090e040[244] = {{"Activate", (void *)Action_Activate, 1},
                                      {"DeActivate", (void *)Action_DeActivate, 1},
                                      {"GoToLevelPath", (void *)Action_GoToLevelPath},
                                      {"SetPath", (void *)Action_SetPath},
                                      {"GoToOriginalPath", (void *)Action_GoToOriginalPath},
                                      {"SnapToLocator", (void *)Action_SnapToLocator, 1},
                                      {"SetLocator", (void *)Batman_Action_SetLocator, 1},
                                      {"SetLocatorSet", (void *)Action_SetLocatorSet},
                                      {"SnapToOrigin", (void *)Action_SnapToOrigin, 1},
                                      {"BigJumpToLocator", (void *)Action_BigJumpToLocator},
                                      {"BigJump", (void *)Action_BigJump},
                                      {"SetDoomedEscapeLocator", (void *)Action_SetDoomedEscapeLocator},
                                      {"SnapToPosition", (void *)Action_SnapToPosition, 1},
                                      {"SnapToSockPosition", (void *)Action_SnapToSockPosition, 1},
                                      {"ContextSetAnimation", (void *)Action_ContextSetAnimation},
                                      {"AnimTimeRandom", (void *)Action_AnimTimeRandom},
                                      {"CanOpenDoors", (void *)Action_CanOpenDoors},
                                      {"CanShootOffScreen", (void *)Action_CanShootOffScreen},
                                      {"KeepWeaponOut", (void *)Action_KeepWeaponOut},
                                      {"SnapWeaponOut", (void *)Action_SnapWeaponOut, 1},
                                      {"ResetContext", (void *)Action_ResetContext},
                                      {"PrefersPlayers", (void *)Action_PrefersPlayers},
                                      {"SetBoltsDontGetDeflectedBack", (void *)Action_SetBoltsDontGetDeflectedBack},
                                      {"CanShootObstructions", (void *)Action_CanShootObstructions},
                                      {"UseBigJumpToJump", (void *)Action_UseBigJumpToJump},
                                      {"SetTaggable", (void *)Action_SetTaggable, 1},
                                      {"CatchUpForbidden", (void *)Action_CatchUpForbidden},
                                      {"CannotDropIn", (void *)Action_CannotDropIn, 1},
                                      {"CanAttack", (void *)Action_CanAttack},
                                      {"NotWithParty", (void *)Action_NotWithParty, 1},
                                      {"TakeDamage", (void *)Action_TakeDamage},
                                      {"TagCharacter", (void *)Action_TagCharacter, 1},
                                      {"CanHitForceObjects", (void *)Action_CanHitForceObjects},
                                      {"AlwaysBackFlip", (void *)Action_AlwaysBackFlip},
                                      {"PlayerSpeederHack", (void *)Action_PlayerSpeederHack},
                                      {"SetAnimSpeedMul", (void *)Action_SetAnimSpeedMul},
                                      {"SetSide", (void *)Action_SetSide, 1},
                                      {"SetStateArea", (void *)Action_SetStateArea},
                                      {"SetOpponent", (void *)Action_SetOpponent},
                                      {"AttackOpponent", (void *)Action_AttackOpponent},
                                      {"EngageOpponent", (void *)Action_EngageOpponent},
                                      {"ShootAtOpponent", (void *)Action_ShootAtOpponent},
                                      {"EngageObject", (void *)Action_EngageObject},
                                      {"GrabVictim", (void *)Action_GrabVictim},
                                      {"EatVictim", (void *)Action_EatVictim},
                                      {"ReleaseVictim", (void *)Action_ReleaseVictim},
                                      {"CanDefend", (void *)Action_CanDefend},
                                      {"DontAimAt", (void *)Action_DontAimAt},
                                      {"CanUseWeapon", (void *)Action_CanUseWeapon},
                                      {"SetBoss", (void *)Action_SetBoss},
                                      {"UpdateSockPos", (void *)Action_UpdateSockPos},
                                      {"UseForce", (void *)Action_UseForce},
                                      {"TriggerBlowUp", (void *)Action_TriggerBlowUp},
                                      {"ForcePush", (void *)Action_ForcePush},
                                      {"DeflectPlayersPart", (void *)Action_DeflectPlayersPart},
                                      {"Kill", (void *)Action_Kill, 1},
                                      {"Explode", (void *)Action_Explode},
                                      {"SetScriptState", (void *)Action_SetScriptState},
                                      {"SetAIOverrideControl", (void *)Action_SetAIOverrideControl},
                                      {"SetLastSafePathPos", (void *)Action_SetLastSafePathPos},
                                      {"SetDontMove", (void *)Action_SetDontMove},
                                      {"DontSetStoppedFlag", (void *)Action_DontSetStoppedFlag},
                                      {"PressSpecialButton", (void *)Action_PressSpecialButton},
                                      {"PressTagButton", (void *)Action_PressTagButton},
                                      {"PressActionButton", (void *)Action_PressActionButton},
                                      {"UseWeapon", (void *)Action_UseWeapon},
                                      {"SetIgnorePlayerItemsTargetting", (void *)Action_SetIgnorePlayerItemsTargetting},
                                      {"SetInvulnerable", (void *)Action_SetInvulnerable},
                                      {"DontPush", (void *)Action_GameDontPush},
                                      {"DontAvoidCharacter", (void *)Action_DontAvoidCharacter},
                                      {"PressJumpButton", (void *)Action_PressJumpButton},
                                      {"AddToSet", (void *)Action_AddToSet},
                                      {"SetSpline", (void *)Action_SetSpline},
                                      {"SetControlSystem", (void *)Action_SetControlSystem},
                                      {"SetZeroAcceleration", (void *)Action_SetZeroAcceleration},
                                      {"FollowDirection", (void *)Action_FollowDirection},
                                      {"BreakFormation", (void *)Action_BreakFormation},
                                      {"FormationMove", (void *)Action_FormationMove},
                                      {"CreateCreatures", FUN_0046b140},
                                      {"SelectRandomSpline", (void *)Action_SelectRandomSpline},
                                      {"CreateSplineCreatures", (void *)Action_CreateSplineCreatures},
                                      {"Launch", (void *)Action_Launch},
                                      {"SetCurrentSpeed", (void *)Action_SetCurrentSpeed},
                                      {"SetRunSpeed", (void *)Action_SetRunSpeed},
                                      {"SetWalkSpeed", (void *)Action_SetWalkSpeed},
                                      {"SetHitPoints", (void *)Action_SetHitPoints, 1},
                                      {"SetShieldHitPoints", (void *)Action_SetShieldHitPoints, 1},
                                      {"SetMessage", (void *)Action_SetMessage, 1},
                                      {"CopyMessage", (void *)Action_CopyMessage},
                                      {"SetScriptParam", (void *)Action_SetScriptParam},
                                      {"AddPart", (void *)Action_AddPart},
                                      {"AddPartDebris", (void *)Action_AddPartDebris},
                                      {"AddExplosion", (void *)Action_AddExplosion},
                                      {"LaunchGuidedMissile", (void *)Action_LaunchGuidedMissile},
                                      {"SetHoverPhase", (void *)Action_SetHoverPhase},
                                      {"UseCurrentSpeed", (void *)Action_UseCurrentSpeed},
                                      {"SetMaxMovementRange", (void *)Action_SetMaxMovementRange},
                                      {"SetDefaultMovementRange", (void *)Action_SetDefaultMovementRange},
                                      {"SetGravityHeight", (void *)Action_SetGravityHeight},
                                      {"ApplyGravity", (void *)Action_ApplyGravity},
                                      {"ConveyorOverride", (void *)Action_ConveyorOverride},
                                      {"IgnoreShoveSystem", (void *)Action_IgnoreShoveSystem},
                                      {"CannotBeSeen", (void *)Action_CannotBeSeen},
                                      {"CannotBeForcedBack", (void *)Action_CannotBeForcedBack},
                                      {"CanTurn", (void *)Action_CanTurn},
                                      {"NoIdleSpeed", (void *)Action_NoIdleSpeed},
                                      {"SetVisibility", (void *)Action_SetVisibility, 1},
                                      {"SetVisibility", (void *)Action_SetVisibility, 1},
                                      {"SpecialObjSetPos", (void *)Action_SpecialObjSetPos, 1},
                                      {"EnableSock", (void *)Action_EnableSock, 1},
                                      {"AddDebris", (void *)Action_AddDebris},
                                      {"JudderGameCamera", (void *)Action_JudderGameCamera},
                                      {"CameraShake", (void *)Action_CameraShake},
                                      {"ResetGameCamera", (void *)Action_ResetGameCamera, 1},
                                      {"PlayCutScene", (void *)Action_PlayCutScene, 1},
                                      {"SetLevelPath", (void *)Action_SetLevelPath},
                                      {"ImmuneToKillTerrain", (void *)Action_ImmuneToKillTerrain},
                                      {"ImmuneToBolts", (void *)Action_ImmuneToBolts},
                                      {"Respawnable", (void *)Action_Respawnable},
                                      {"SetPathCnxFlag", (void *)Action_SetPathCnxFlag, 1},
                                      {"SetHint", (void *)Action_SetHint},
                                      {"SetHintComplete", (void *)Action_SetHintComplete},
                                      {"CancelHint", (void *)Action_CancelHint},
                                      {"CnxController", (void *)Action_CnxController},
                                      {"CnxHelper", (void *)Action_CnxHelper},
                                      {"PlaySfx", (void *)Action_PlaySfx},
                                      {"CameraCut", (void *)Action_CameraCut, 1},
                                      {"DynamicCameraCut", FUN_004608d0, 1},
                                      {"EndCameraCut", (void *)Action_EndCameraCut, 1},
                                      {"DontRaycastLOS", (void *)Action_DontRaycastLOS},
                                      {"SetForceBack", (void *)Action_SetForceBack, 1},
                                      {"FaceCamera", (void *)Action_FaceCamera},
                                      {"FaceCharacter", (void *)Action_FaceCharacter},
                                      {"SpinOnSpot", (void *)Action_SpinOnSpot},
                                      {"FollowCharacter", (void *)Action_FollowCharacter},
                                      {"FollowPlayer", (void *)Action_GameFollowPlayer},
                                      {"MoveForward", (void *)Action_MoveForward},
                                      {"SetFormationCommander", (void *)Action_SetFormationCommander},
                                      {"RemoveThrownForceObjects", (void *)Action_RemoveThrownForceObjects},
                                      {"AlwaysTriggerObstacle", (void *)Action_AlwaysTriggerObstacle},
                                      {"CanTriggerObstacle", (void *)Action_CanTriggerObstacle},
                                      {"StopObstacleLooping", (void *)Action_StopObstacleLooping},
                                      {"PlayGizObstacle", (void *)Action_PlayGizObstacle, 1},
                                      {"PlayObstacle", (void *)Action_PlayGizObstacle, 1},
                                      {"PlayGizSpecial", (void *)Action_PlayGizSpecial, 1},
                                      {"SetObstacleToEnd", (void *)Action_SetObstacleToEnd, 1},
                                      {"HelpWithTriggers", (void *)Action_HelpWithTriggers},
                                      {"HelpWithCarry", (void *)FUN_00463400},
                                      {"UseTriggerSet", (void *)Action_UseTriggerSet},
                                      {"PullLever", (void *)Action_PullLever},
                                      {"UsePanel", (void *)Action_UsePanel},
                                      {"UseTechno", (void *)Action_UseTechno},
                                      {"UseGrapple", (void *)Action_UseGrapple},
                                      {"PickUpItem", (void *)Action_PickUpItem},
                                      {"InitMonkeyItem", FUN_00464390},
                                      {"ReleaseLocator", (void *)Action_ReleaseLocator},
                                      {"AssignLocator", (void *)Action_AssignLocatorInSet},
                                      {"GetLocatorFromSet", (void *)Action_GetLocatorFromSet},
                                      {"MoveAwayFromLastAttacker", (void *)Action_MoveAwayFromLastAttacker},
                                      {"ProbeDroid", (void *)Action_ProbeDroid},
                                      {"AlertCreatures", (void *)Action_AlertCreatures},
                                      {"SetLastAttacker", (void *)Action_SetLastAttacker},
                                      {"LinkTurretToController", (void *)Action_LinkTurretToController},
                                      {"TakeOver", (void *)Action_TakeOver, 1},
                                      {"ReleaseTakeOver", (void *)Action_ReleaseTakeOver, 1},
                                      {"RegisterTakeOverObject", (void *)Action_RegisterTakeOverObject},
                                      {"SetTakeOverTarget", (void *)Action_SetTakeOverTarget},
                                      {"ClearTakeOverTarget", (void *)Action_ClearTakeOverTarget},
                                      {"AddGameMsgCount", (void *)Action_AddGameMsgCount, 1},
                                      {"AddMiscPickups", (void *)Action_AddMiscPickups},
                                      {"CanBeCarried", (void *)Action_CanBeCarried, 1},
                                      {"CanBeTargettedByCable", (void *)Action_CanBeTargettedByCable, 1},
                                      {"IgnoreLastSafePathPos", (void *)Action_IgnoreLastSafePathPos},
                                      {"AwkwardShapeOverride", (void *)Action_AwkwardShapeOverride},
                                      {"IgnoreSlideTerrain", (void *)Action_IgnoreSlideTerrain},
                                      {"SplineFollowTerrain", (void *)Action_SplineFollowTerrain},
                                      {"SetLayer", (void *)Action_SetLayer},
                                      {"CreateRider", (void *)Action_CreateRider},
                                      {"AddTorpedoPacket", (void *)Action_AddTorpedoPacket, 1},
                                      {"ThrowDetonator", (void *)Action_ThrowDetonator},
                                      {"SetScaleOverride", (void *)Action_SetScaleOverride},
                                      {"DisableNarrowSocks", (void *)Action_DisableNarrowSocks, 1},
                                      {"UseTimeBasedUpdate", (void *)Action_UseTimeBasedUpdate},
                                      {"ForceLightning", (void *)Action_ForceLightning},
                                      {"WalkBackwards", (void *)Action_WalkBackwards},
                                      {"AddScriptProcessor", (void *)Action_AddScriptProcessor},
                                      {"SetUseOneAtOnce", (void *)Action_SetUseOneAtOnce},
                                      {"SetAO_MaxAttackers", (void *)Action_SetAO_MaxAttackers},
                                      {"SetAO_AttackersPerRow", (void *)Action_SetAO_AttackersPerRow},
                                      {"SetAO_RowDist", (void *)Action_SetAO_RowDist},
                                      {"SetAO_InitRowDist", (void *)Action_SetAO_InitRowDist},
                                      {"SetTechnoComplete", (void *)Action_SetTechnoComplete},
                                      {"LetGoOfBalloon", (void *)Action_LetGoOfBalloon},
                                      {"DrawBossHitPoints", (void *)Action_DrawBossHitPoints, 1},
                                      {"CompleteLevel", (void *)Action_CompleteLevel, 1},
                                      {"GoToNewLevel", (void *)Action_GoToNewLevel},
                                      {"CircleLocator", (void *)Action_CircleLocator},
                                      {"GizmoActivate", (void *)Action_GizmoActivate},
                                      {"GizmoSetVisibility", (void *)Action_GizmoSetVisibility},
                                      {"TurnOnPickup", (void *)Action_TurnOnPickup},
                                      {"CanHelpWithTriggers", (void *)Action_OnlyActiveWhenTakenOver},
                                      {"IgnoreTriggerSet", (void *)Action_IgnoreTriggerSet},
                                      {"CanCollideWithObjects", (void *)Action_CanCollideWithObjects},
                                      {"SetShootOpponents", (void *)Action_SetShootOpponents},
                                      {"PartyCanBeUnderCover", (void *)Action_PartyCanBeUnderCover},
                                      {"IgnoreTurnAroundSpline", (void *)Action_IgnoreTurnAroundSpline},
                                      {"CanMoveWhenDeactivated", (void *)Action_CanMoveWhenDeactivated},
                                      {"ProcessScriptWhenDeactivated", (void *)Action_ProcessScriptWhenDeactivated},
                                      {"DontAttack", (void *)Action_DontAttack},
                                      {"CanPullLevers", (void *)Action_CanPullLevers},
                                      {"DontTargetOthersOpponent", (void *)Action_DontTargetOthersOpponent},
                                      {"AttachToDynamicGrapple", (void *)Action_AttachToDynamicGrapple},
                                      {"SetDeflectBolts", (void *)Action_SetDeflectBolts},
                                      {"AddItem", (void *)Action_AddItem},
                                      {"TagHint", (void *)Action_TagHint},
                                      {"StunOpponent", (void *)Action_StunOpponent},
                                      {"MoveNode", (void *)Action_MoveNode},
                                      {"SetCanBeMindControlled", (void *)Action_SetCanBeMindControlled},
                                      {"ThrowItem", (void *)Action_ThrowItem},
                                      {"SetGenericGoon", (void *)Action_SetGenericGoon},
                                      {"DropCurrentItem", (void *)Action_DropCurrentItem},
                                      {"SetWoozy", (void *)Action_SetWoozy},
                                      {"ForceDropSuperCarryItems", (void *)Action_ForceDropSuperCarryItems},
                                      {"AIScriptAnimContextReset", (void *)Action_AIScriptAnimContextReset},
                                      {"CreateRailCreature", (void *)Action_CreateRailCreature},
                                      {"ResetContextAIAnimation", (void *)Action_ResetContextAIAnimation},
                                      {"BlowupSuperCarryItem", (void *)Action_BlowupSuperCarryItem},
                                      {"SetCapability", (void *)Action_SetCapability},
                                      {"CanUseSupercarry", (void *)Action_CanUseSupercarry},
                                      {"IgnorePhobia", (void *)Action_IgnorePhobia},
                                      {"ResetMonkeyBanana", (void *)FUN_0046a690},
                                      {"SetFlockAntinodeActive", (void *)Action_SetFlockAntinodeActive},
                                      {"AttachNodeToPlatform", (void *)Action_AttachNodeToPlatform},
                                      {"PlayerItemIgnoreLOS", (void *)Action_PlayerItemIgnoreLOS},
                                      {"NoFightingZone", (void *)Action_NoFightingZone},
                                      {"SetHeadlights", (void *)Action_SetHeadlights},
                                      {"AllowFightingInMiniCut", (void *)FUN_0046aa80},
                                      {"SetDontDrawNumFrames", (void *)Action_SetDontDrawNumFrames},
                                      {"DisableWhip", (void *)Action_DisableWhip},
                                      {"TurnToFaceOpponent", FUN_00461e00},
                                      {"PlayOverlay", (void *)Action_PlayOverlay},
                                      {"GetOutRideObject", (void *)Action_GetOutRideObject},
                                      {"GetInRideObject", (void *)Action_GetInRideObject},
                                      {0}};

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
