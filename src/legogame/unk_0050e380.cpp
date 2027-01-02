// legogame/unk_0050e380.cpp: the chasing water, Mola Ram, truck chase, vial
// deal and motorbike levels, and fighting from a rail creature.
#include <new>
#include <string.h>
#include "legogame/levels_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/gameapi/rail_unk.h"
#include "legoapi/render/fx/edsplines.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk0091cc54 = 3;

struct SOCKPOSITION_s { // size 4
    u8 position;
    i8 sock;     // 0x01
    i16 segment; // 0x02
};

struct PLAYERITEMTYPE_s {
    u8 pad0[0xf4];
    nuhspecial_s special; // 0xf4
};

struct DEBRISTYPE_s { // size 0x14
    i32 effect;
    u8 pad4[0x14 - 4];
};

struct DEBRISSYS_s {
    u8 pad0[8];
    DEBRISTYPE_s *types; // 0x08
};

struct APICHARSYS_s {
    u8 pad0[0x18];
    CHARACTERMODEL_s *models; // 0x18
    i16 *model_ids;           // 0x1c, by character
};

struct PLUG_s { // size 0x40
    u8 pad0[0x10];
    nuvec_s position; // 0x10
    u8 pad1c[0x26 - 0x1c];
    u8 hidden : 1; // 0x26
    u8 pad27[0x2c - 0x27];
    i16 active; // 0x2c
    u8 pad2e[0x40 - 0x2e];
};

struct PLUGSYS_s {
    PLUG_s *plugs;
};

// GameObject_s from 0x94c on.
struct CONTEXTVIEW_s { // size 0x84
    u8 pad0[0x6e];
    i16 animation; // 0x6e
    u8 pad70[0x74 - 0x70];
    u8 b74;
    u8 b75;
    u8 b76;
    u8 b77;
    u8 b78;
    u8 b79;
    u8 b7a;
    i8 special_move; // 0x7b
    u8 b7c;
    u8 pad7d[3];
    u32 flags; // 0x80
};

#define LEVEL_ID(LEVEL) (*(i16 *)((u8 *)(LEVEL) + 0x62))
#define DEBRIS_EFFECT(INDEX) (((DEBRISSYS_s *)WORLD->p138)->types[INDEX].effect)
#define CHARACTER_MODEL(ID) (&apicharsys->models[apicharsys->model_ids[ID]])
#define MIN(A, B) ((A) < (B) ? (A) : (B))

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos, i32 count, f32 time, i16 a, i16 b, numtx_s *c);
extern "C" void ComplexSockPosition(SOCKSYS_s *sock_sys, nuvec_s *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION_s *result);
extern "C" f32 MidDistanceFromSockStart(SOCKSYS_s *system, SOCKPOSITION_s *position);
extern "C" void GoToNewLevel(i32 level_index);
extern "C" char *NuSpecialGetName(nuhspecial_s *sp);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" int NuStrCmp(const char *a, const char *b);
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" f32 NuFmod(f32 a, f32 b);
extern "C" f32 NuRandFloat(void);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
extern "C" f32 NuVecMag(nuvec_s *v);
extern "C" f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
extern "C" f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
extern "C" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuMtxSetRotationZ(numtx_s *m, i32 a);
extern "C" void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1);
extern "C" void NuMtxScale(numtx_s *m, nuvec_s *s);
extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" void KillParts(GameObject_s *obj, i32 a, i32 b, i32 c, f32 d, i32 e, i32 f, f32 g);
extern "C" i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
i32 StunGameObject(GameObject_s *target, GameObject_s *by, f32 time, i32 flags);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);
i32 ObjHitObj_Flags(GameObject_s *object);
u32 ObjBlocking(GameObject_s *object);
struct Obj005dfb50;
i32 CannotKill(Obj005dfb50 *obj);
struct gameobject_s;
i32 NewBlockAction(gameobject_s *obj);
i32 Cheats_CheckFlags(u32 flags);
i32 FUN_0060bd60(GameObject_s *obj, GameObject_s *target, i32 kind);
i32 FUN_0060bb20(i32 move);
i32 FUN_0060bb40(i32 move);
u32 FUN_0060bc20(i32 idx, u32 mask);
void FUN_0060bd00(i32 move, GameObject_s *obj, void *context);
void FUN_00595c80(GameObject_s *obj);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);
extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, ANIMPACKET_s *packet);
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void SetWeaponIn(GameObject_s *object);
void SetWeaponOut(GameObject_s *object);
extern "C" void FastWeaponOut(GameObject_s *object, i32 force_sound);
void SetFlicker(GameObject_s *object, f32 duration);
extern "C" void TakeHitRumble(GameObject_s *object, f32 strength);
extern "C" void HitRumble(GameObject_s *object);
struct NetCharView;
i32 NetCharMatches(NetCharView *p, i32 v);
void FUN_00609ef0(char *obj, i32 blowup, i32 a);
extern "C" void NewRumble(nupad_s *pad, f32 strength, i32 frames);
extern "C" void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
extern "C" void GameCam_HitJudder(void);
extern "C" i32 qrand(void);
extern "C" void PlaySfx(char *name, nuvec_s *position);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern "C" void Hint_SetHintFromId(i32 id, i32 force, i32 allow_completed);
void Hint_SetComplete(i32 id);
extern "C" i32 Text_ExpandButtonString(char *input, char *output);
extern "C" GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);
extern "C" void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, u8 red, u8 green, u8 blue, f32 scale);
struct GAMEPAD_s;
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
f32 FUN_00638800(nugspline_s *spline, nuvec_s *point, nuvec_s *nearest, i32 *point_1, i32 *point_2);
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
struct Unk005f8400View;
void Unk_005f8400(Unk005f8400View *hint);
extern "C" i32 NewPlayerCharacter(GameObject_s *object, i32 id, i32 old_id, i32 a);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type, char *name);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);
extern "C" void FUN_004e1a20(i16 *ids, u8 *found, f32 *alphas, i32 count, nuhspecial_s *special, nuhspecial_s *found_special);
i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *object, i32 a, nuhspecial_s *special, i32 locator, i32 b, numtx_s *mtx, i32 c,
                           u32 d, numtx_s *e, nuvec_s *f, f32 g, f32 h, i32 i, numtx_s *j);
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 mode);
u32 FUN_005d6ac0(i32 idx);
struct Unklb1x_5f2_880Set;
void Unk_005d68d0(Unklb1x_5f2_880Set *set, f32 *pos, f32 r, u32 color);

extern GameObject_s *Obj;
extern "C" i32 HIGHGAMEOBJECT;
extern "C" nuvec_s v001;
extern struct TIMER_s GameTimer;
extern struct GAMECAMERA_s *GameCam;
extern "C" i32 ShadowMode;
extern i32 LookAtBoth;
extern f32 MissionPlayerIconSize;
extern "C" f32 game_pulse;
extern ADDGAMEMSG_s AddGameMsg_Default;
extern CHARCONTEXTINFO_s *CInfo;
extern APICHARSYS_s *apicharsys;
extern i32 plug_gizmotype_id;
extern i32 gizmopickup_typeid;
extern i32 giztimer_gizmotype_id;
extern i32 whipper_gizmotype_id;
extern i32 buildit_gizmotype_id;
extern i32 LEGOCONTEXT_HOLD;
extern i32 g_unk00933c1c;
extern i32 g_unk00933c2c;
extern i32 g_unk00935584;
extern i32 g_unk009b5598;
extern u8 g_unk009aceb7[];
extern i32 g_unk00acc2f4;
extern i32 (*g_unk00acc2f8)(GameObject_s *obj, GameObject_s *target);
extern void (*g_unk00acc2fc)(GameObject_s *obj, nuvec_s *position);
extern void (*g_unk00acc300)(GameObject_s *obj, GameObject_s *target);
extern i32 g_unk00acc304;
extern i32 g_unk00acc308;
extern u8 *g_unk00aae224;
extern char *g_unk00909960;
extern u8 g_unk00920825;
extern i16 g_unk009087b8;
extern i16 g_unk009089f0;
extern i16 g_unk009089f4;
extern i16 g_unk00908a4c;
extern i16 g_unk00908a7c;
extern i16 g_unk00908a80;
extern i16 g_unk00908aa4;
extern LEVELDATA_s *g_unk009c38cc;
extern LEVELDATA_s *g_unk009c38d4;
extern LEVELDATA_s *g_unk009c38dc;
extern LEVELDATA_s *g_unk009c38e4;
extern LEVELDATA_s *g_unk009c38e8;
extern AILOCATOR_s *g_unk009c3394[4];

static i16 g_unk0091cc58 = 10;
static i16 g_unk0091cc5c = 5;
static i16 g_unk0091cc60 = 10;
static i16 g_unk0091cc64 = 5;
static char *g_unk0091cd38[4] = {
    "chasing_water1",
    "BattleOnTheBridge_a_Art:chasing_water",
    "chasing_water_LG1",
    "BattleOnTheBridge_a_Art:chasing_water_LG",
};
static f32 g_unk0091cd48 = 2.0f;
static f32 g_unk0091cd4c = 2.0f;
static nuvec_s g_unk0091cd50 = {-17.666f, 2.146f, -0.206f};
static nuvec_s g_unk0091cd60 = {-17.666f, 2.146f, -1.092f};

static GameObject_s *g_unk009c9bf0;
static SOCKPOSITION_s g_unk009c9bf4;
static f32 g_unk009c9c2c;
static i32 g_unk009c9c30;

// The four thugs with the vial.
static struct {
    GameObject_s *thugs[4];         // 0x00
    GIZAIMESSAGE_s *messages[4];    // 0x10
    PLAYERITEMTYPE_s *vial;         // 0x20
    PLAYERITEMTYPE_s *diamond;      // 0x24
    nuhspecial_s icon_thug;         // 0x28
    nuhspecial_s icon_thug_diamond; // 0x34
    nuhspecial_s icon_diamond;      // 0x40
    i16 ids[4];                     // 0x4c
    u8 found[4];                    // 0x54
    f32 alphas[4];                  // 0x58
    f32 timer;                      // 0x68
} g_unk009c9c38;

static nugspline_s *g_unk009c9ca4; // "rail_1"
static nugspline_s *g_unk009c9ca8; // "rail_2"
// The forklift and who drives it.
static AILOCATOR_s *g_unk009c9cac;
static GameObject_s *g_unk009c9cb0;
static GameObject_s *g_unk009c9cb8;
static i32 g_unk009c9cbc[8];
i32 g_unk009c9cdc;
static i32 g_unk009c9ce0;
static i32 g_unk009c9ce4;
extern i32 g_unk009c4678;
extern nuvec_s g_unk009caacc;

static f32 NuSinApprox_0050e380(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_0050e380(i32 angle) {
    return NuSinApprox_0050e380(angle);
}

static f32 NuCosApprox_0050e440(i32 angle) {
    return NuSinApprox_0050e380(angle + 0x4000);
}

f32 Unk_InlineUser_0050e440(i32 angle) {
    return NuCosApprox_0050e440(angle);
}

static void VuVecSet_0050e460(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0050e460(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0050e460(v, x, y, z, w);
}

struct Unk_0050e490_s {
    u8 unk_00[0x475];
    u8 value; // 0x475
    u8 Get();
};

u8 Unk_0050e490_s::Get() {
    return value;
}

void FUN_0050e4a0(WORLDINFO_s *world) {
    LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "Maharajah");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "Phase", NULL);
}

// The Maharajah sparkles until he is freed.
void FUN_0050e4f0(void) {
    if (LevAIMessage[0] == NULL || LevAIMessage[0]->value >= 4.0f) {
        return;
    }
    if (LevGameObject[0] != NULL && (LevGameObject[0]->flags1fc & 0x1000)) {
        AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(150), &LevGameObject[0]->v80, 0x1e, FRAMETIME, 0, 0, NULL);
        AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(151), &LevGameObject[0]->v80, 0x3c, FRAMETIME, 0, 0, NULL);
    }
}

// Hides the chasing water of the other art style.
void FUN_0050e5d0(WORLDINFO_s *world) {
    GAMEANIMOBJ_s *object_1;
    GAMEANIMOBJ_s *object_2;
    i32 done_1;
    i32 done_2;
    i32 hidden_1;
    i32 hidden_2;
    char *name_1;
    char *name_2;
    LevGizObst[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle1");
    LevGizObst[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "WATER2");
    g_unk009c9bf4.sock = -1;
    g_unk009c9bf4.segment = -1;
    g_unk009c9cdc = 0;
    object_1 = NULL;
    object_2 = NULL;
    done_1 = 0;
    hidden_1 = 0;
    hidden_2 = 0;
    done_2 = 0;
    if (LevGizObst[0] != NULL) {
        object_1 = LevGizObst[0]->parts->objects;
    }
    if (object_1 == NULL) {
        done_1 = 1;
    }
    if (LevGizObst[1] != NULL) {
        object_2 = LevGizObst[1]->parts->objects;
    }
    if (object_2 == NULL) {
        done_2 = 1;
    }
    name_1 = g_unk00920825 ? g_unk0091cd38[3] : g_unk0091cd38[1];
    name_2 = g_unk00920825 ? g_unk0091cd38[2] : g_unk0091cd38[0];
    while (!hidden_1 && !done_1) {
        if (NuStrCmp(NuSpecialGetName(&object_1->special), name_1) == 0) {
            NuSpecialSetVisibility(&object_1->special, 0);
            hidden_1 = 1;
            object_1->serialized_flags |= 1;
        } else {
            object_1 = LevGizObst[0]->parts->objects->next;
        }
        if (object_1 == NULL) {
            done_1 = 1;
        }
    }
    while (!hidden_2 && !done_2) {
        if (NuStrCmp(NuSpecialGetName(&object_2->special), name_2) == 0) {
            NuSpecialSetVisibility(&object_2->special, 0);
            object_2->serialized_flags |= 1;
            hidden_2 = 1;
        } else {
            object_2 = LevGizObst[1]->parts->objects->next;
        }
        if (object_2 == NULL) {
            done_2 = 1;
        }
    }
}

// The water has caught a player: the level starts again.
void FUN_0050e7d0(WORLDINFO_s *world) {
    i32 caught = 0;
    i32 i;
    if (LevGizObst[0] != NULL && (LevGizObst[0]->parts->flags_low & 1)) {
        f32 distance;
        ComplexSockPosition(world->sock_sys, &LevGizObst[0]->v28, g_unk009c9bf4.sock, g_unk009c9bf4.segment, &g_unk009c9bf4);
        distance = MidDistanceFromSockStart(world->sock_sys, &g_unk009c9bf4);
        for (i = 0; i < 2; i++) {
            if (Player[i] != NULL && (Player[i]->b1fc & 0x80)) {
                if (NuVecXZDist(&Player[i]->position, &LevGizObst[0]->v28, NULL) < 1.0f) {
                    caught = 1;
                } else if (Player[i]->sock_id == g_unk009c9bf4.sock &&
                           MidDistanceFromSockStart(world->sock_sys, (SOCKPOSITION_s *)&Player[i]->sock_pos870) < distance) {
                    caught = 1;
                    break;
                }
            }
        }
        if (caught) {
            if (!FreePlay && g_unk009c38dc != NULL) {
                g_unk009c9cdc = 1;
                GoToNewLevel(LEVEL_ID(g_unk009c38d4));
            } else {
                GoToNewLevel(LEVEL_ID(g_unk009c38dc));
            }
        }
    }
}

void Unk_0050e950(void) {
}

void FUN_0050e960(WORLDINFO_s *world) {
    LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "molaram");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "MolaRamAttackPhase", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "SendReinforcements", NULL);
    LevAIMessage[2] = CheckGizAIMessage(gizaimessagesys, "BossFightPhase", NULL);
    LevAIMessage[3] = CheckGizAIMessage(gizaimessagesys, "RopesOn", NULL);
    LevGizmo[0] = GizmoFindByName(world->gizmoSys2b0c, plug_gizmotype_id, "plug1");
    LevGizmo[1] = GizmoFindByName(world->gizmoSys2b0c, plug_gizmotype_id, "plug2");
    LevGizmo[2] = GizmoFindByName(world->gizmoSys2b0c, plug_gizmotype_id, "plug3");
    LevGizmo[3] = GizmoFindByName(world->gizmoSys2b0c, plug_gizmotype_id, "plug4");
    LevArea[0] = AISysFindArea(WORLD->aiSys2bf8, "AREA_PLAYERSAFE");
    g_unk009c3394[0] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC_BRIDGE_C");
    g_unk009c9ce0 = 0;
    g_unk009c9ce4 = 0;
}

static i32 OutOfArea_0050eaf0(GameObject_s *obj, AIAREA_s *area) {
    if (area != NULL) {
        u64 mask = obj->area_mask;
        AIAreaOwner_s *owner;
        if (mask != 0 && (owner = (AIAreaOwner_s *)area->owner) != NULL && owner->areas != NULL) {
            return (mask & (1i64 << (area - owner->areas))) == 0;
        }
    }
    return 0;
}

static void SetWeaponFlag_0050eaf0(void) {
    LevGameObject[0]->weapon_out = (LevGameObject[0]->flags130c & 0x40000) || LevGameObject[0]->weapon_scale_state == 1;
}

// The fight on the bridge: Mola Ram takes hold of a player, who has to be
// freed.
void FUN_0050eaf0(WORLDINFO_s *world) {
    i32 stunned = 0;
    i32 i;
    char text[0x80];
    char button[0x100];
    CONTEXTVIEW_s context;
    ADDGAMEMSG_s message;
    for (i = 0; i < 4; i++) {
        if (LevGizmo[i] != NULL) {
            if (LevAIMessage[3]->value == 0.0f) {
                ((PLUG_s *)LevGizmo[i]->object)->hidden = 1;
            } else {
                ((PLUG_s *)LevGizmo[i]->object)->hidden = 0;
                if (((PLUG_s *)LevGizmo[i]->object)->active == 0) {
                    AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(150), &((PLUG_s *)LevGizmo[i]->object)->position, 0x5a, FRAMETIME,
                                                      g_unk0091cc60, g_unk0091cc58, NULL);
                    AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(151), &((PLUG_s *)LevGizmo[i]->object)->position, 0x78, FRAMETIME,
                                                      g_unk0091cc5c, g_unk0091cc64, NULL);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (Player[i] != NULL && (Player[i]->flags1fc & 0x1000) && (Player[i]->flags1fc & 1) && (Player[i]->flags1fc & 0x80) &&
            OutOfArea_0050eaf0(Player[i], LevArea[0])) {
            Player[i]->flags140c |= 0x400000;
            Player[i]->flags140c |= 0x800000;
            KillParts(Player[i], -1, -1, 1, 0.0f, 0, 0, 0.0f);
            KillGameObject(Player[i], 3, 0);
        }
    }
    if (LevGameObject[0] == NULL) {
        LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "molaram");
        g_unk009c9ce0 = 0;
    } else if (LevAIMessage[0]->value == 1.0f) {
        AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(150), &LevGameObject[0]->v80, 0x3c, FRAMETIME, 0, 0, NULL);
        AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(151), &LevGameObject[0]->v80, 0x5a, FRAMETIME, 0, 0, NULL);
        g_unk009c9ce0 = 1;
    } else if (LevAIMessage[0]->value == 2.0f && g_unk009c9ce0 != LevAIMessage[0]->value) {
        LevGameObject[1] = LevGameObject[0]->p374->object;
        if (LevGameObject[1] != NULL) {
            i32 move = FUN_0060bd60(LevGameObject[0], LevGameObject[1], 0x200);
            f32 blend;
            if (move == -1) {
                stunned = 1;
                move = 5;
            }
            context = *(CONTEXTVIEW_s *)((u8 *)LevGameObject[0] + 0x94c);
            context.special_move = move;
            context.flags |= 0x400;
            context.animation = FUN_0060bb20((i8)move);
            context.flags &= ~0x80;
            context.b76 = 2;
            context.b7c = 0;
            context.flags &= ~1;
            f32 duration = AnimDuration(LevGameObject[0]->type15b0, context.animation, 0.0f, 0.0f, 0);
            *(CONTEXTVIEW_s *)((u8 *)LevGameObject[0] + 0x94c) = context;
            LevGameObject[0]->b9db = 0x26;
            LevGameObject[0]->flags9e4 &= ~0x40;
            LevGameObject[0]->b9c0 = 0;
            LevGameObject[0]->f98c = duration;
            blend = (LevGameObject[0]->flags9e4 & 1) ? 0.2f : 0.0f;
            LevGameObject[0]->f998 = blend;
            if (!LevGameObject[0]->facing_reversed) {
                LevGameObject[0]->f98c += LevGameObject[0]->f998;
            }
            if (!(LevGameObject[0]->p54->p24->flags148 & 0x80)) {
                FUN_00595c80(LevGameObject[0]);
            }
            if (LevGameObject[0]->p54->p24->flags13c & 0x20) {
                LevGameObject[0]->weapon_out = 1;
                SetWeaponOut(LevGameObject[0]);
            } else {
                SetWeaponFlag_0050eaf0();
                SetWeaponIn(LevGameObject[0]);
            }
            if (LevGameObject[0]->force_target != NULL && LevGameObject[0]->special_move != -1) {
                *(nuvec_s *)((u8 *)LevGameObject[0] + 0x94c) = LevGameObject[0]->v80;
                if (stunned != 1) {
                    LevGameObject[1]->b9db = 0x30;
                    LevGameObject[1]->special_move = LevGameObject[0]->special_move;
                    LevGameObject[1]->force_target = LevGameObject[0];
                    LevGameObject[1]->s9d0 = FUN_0060bb40(LevGameObject[1]->special_move);
                    LevGameObject[1]->f98c = AnimDuration(LevGameObject[1]->type15b0, LevGameObject[1]->s9d0, 0.0f, 0.0f, 0);
                    ResetAnimPacket((ANIMPACKET_s *)LevGameObject[1]->anim_packet, -1);
                }
                LevGameObject[0]->facing_angle = NuAtan2D(LevGameObject[1]->position.x - LevGameObject[0]->position.x,
                                                          LevGameObject[1]->position.z - LevGameObject[0]->position.z);
                if (stunned != 1) {
                    LevGameObject[1]->facing_angle = LevGameObject[0]->facing_angle + 0x8000;
                    FUN_0060bd00(LevGameObject[1]->special_move, LevGameObject[0], (u8 *)LevGameObject[1] + 0x94c);
                } else {
                    StunGameObject(LevGameObject[1], LevGameObject[0], 2.5f, 0x80000);
                }
                LevGameObject[0]->flags1410 |= 0x1000000;
                LevGameObject[0]->invulnerable_except = 0x140;
                LevGameObject[0]->flags1410 |= 0x4000;
            }
            if (!g_unk009c9ce4 && !g_unk009aceb7[((u8 *)WORLD->area)[0x80] << 4]) {
                Hint_SetHintFromId(0x38c, 0, 1);
                g_unk009c9ce4 = 1;
                g_unk009c9bf0 = LevGameObject[1];
            }
            g_unk009c9ce0 = 2;
        } else {
            g_unk009c9ce0 = 1;
        }
    } else if (LevAIMessage[0]->value == 3.0f && g_unk009c9ce0 != LevAIMessage[0]->value) {
        ObjHitObj(LevGameObject[0], LevGameObject[1], 1, 0, 0, 1);
        g_unk009c9ce0 = 3;
    }
    if (LevAIMessage[0]->value != 2.0f && g_unk009c9c30 != 1) {
        g_unk009c9bf0 = NULL;
        g_unk009c9ce4 = 0;
    }
    if (LevAIMessage[0]->value == 2.0f && g_unk009c9bf0 == player && g_unk009c9c30 == 0 && player2 == NULL) {
        nuvec_s position;
        f32 amount;
        u16 phase;
        u8 index;
        position = LevGameObject[1]->upper_position;
        index = LevGameObject[1]->b259;
        amount = LevGameObject[1]->radius * 0.05f;
        index &= 7;
        phase = (u16)(index << 13);
        position.x = NuSinApprox_0050e380((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) + phase) * amount + position.x;
        position.y = amount * 0.75 * NuSinApprox_0050e380((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) / 1.174f * 65536.0) + phase) +
                     position.y;
        position.z =
            NuSinApprox_0050e380((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) / 1.259f * 65536.0) + phase) * amount + position.z;
        NuStrCpy(text, g_unk00909960);
        Text_ExpandButtonString(button, text);
        message = AddGameMsg_Default;
        message.scale = 0.7f;
        message.text = text;
        message.position = &position;
        message.alpha =
            (u8)(i32)(NuSinApprox_0050e380((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 24.0 + 104.0);
        message.flags = 0x1083;
        message.b4f = 4;
        AddGameMsg(&message);
    } else if (LevAIMessage[0]->value == 2.0f && player2 == NULL) {
        g_unk009c9c30 = 1;
    }
}

static f32 FUN_0050f7a0(nuvec_s *from, nuvec_s *to, nugspline_s *spline, f32 radius, nuvec_s *out, i32 *side) {
    nuvec_s delta;
    nuvec_s direction;
    SPLINEPOS_s to_place;
    SPLINEPOS_s from_place;
    i32 point_1;
    i32 point_2;
    i32 result;
    f32 distance;
    u16 angle;
    if (spline == NULL) {
        return 1000000000.0f;
    }
    distance = FUN_00638800(spline, to, &delta, &point_1, &point_2);
    if (point_1 > point_2) {
        i32 swap = point_1;
        point_1 = point_2;
        point_2 = swap;
    }
    NuVecSub(&direction, &spline->pts[point_1], &spline->pts[point_2]);
    angle = -NuAtan2D(direction.x, direction.z);
    NuVecXZDistSqr(&spline->pts[point_1], to, &delta);
    NuVecRotateY(&delta, &delta, angle);
    if (from != NULL) {
        Unk005a22f0(from, &from_place, spline, 1, -1, -1);
        Unk005a22f0(to, &to_place, spline, 1, -1, -1);
    }
    if (delta.z <= 0.0f) {
        result = 4;
    } else if (from != NULL && from_place.along > to_place.along) {
        result = 4;
    } else if (from != NULL && to_place.along - 0.1f > from_place.along) {
        result = 0;
    } else if (delta.x > radius * 0.5f) {
        result = 3;
    } else if (delta.x < -(radius * 0.5f)) {
        result = 2;
    } else {
        result = 1;
    }
    if (out != NULL) {
        *out = delta;
    }
    if (side != NULL) {
        *side = result;
    }
    return distance;
}

// The nearest blowup to shoot at from the rail.
GIZMOBLOWUP_s *FUN_0050f9a0(GameObject_s *obj, u16 angle, nuvec_s *position, f32 range, f32 extra, nugspline_s *spline, i32 *wanted) {
    i32 side = 0;
    i32 best_side = 0;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZMOBLOWUP_s *blowup = world->gizmo_blowups;
    GIZMOBLOWUP_s *best;
    f32 best_distance;
    i32 i;
    if (blowup == NULL) {
        return NULL;
    }
    best = NULL;
    best_distance = range * range;
    if (g_unk009c9ca4 == NULL) {
        g_unk009c9ca4 = (nugspline_s *)edSpline_SplineFind(world, "rail_1");
    }
    if (g_unk009c9ca8 == NULL) {
        g_unk009c9ca8 = (nugspline_s *)edSpline_SplineFind(world, "rail_2");
    }
    for (i = 0; i < WORLD->gizmo_blowup_count; i++, blowup++) {
        i32 skip = 0;
        nuvec_s delta;
        f32 distance;
        if ((blowup->flags & 1) || !(blowup->flags & 0x4000) || !(blowup->flags & 0x800000) || !(blowup->flags & 0x8000) ||
            ((blowup->draw_flags & 0x20) && !ShadowMode)) {
            continue;
        }
        distance = NuVecDistSqr(position, &blowup->mid_position, &delta);
        if (extra > 0.0f) {
            f32 reach = extra + blowup->fb4;
            if (distance < reach * reach) {
                continue;
            }
        }
        if (spline != NULL) {
            f32 reach = FUN_0050f7a0(position, &blowup->mid_position, spline, obj->radius, &delta, &side);
            if (side != 1) {
                if (spline == g_unk009c9ca4) {
                    i32 other_side;
                    f32 other = FUN_0050f7a0(position, &blowup->mid_position, g_unk009c9ca8, obj->radius, NULL, &other_side);
                    if (other_side == 1 || (other_side == side && reach > other)) {
                        skip = 1;
                    }
                } else if (spline == g_unk009c9ca8) {
                    i32 other_side;
                    f32 other = FUN_0050f7a0(position, &blowup->mid_position, g_unk009c9ca4, obj->radius, NULL, &other_side);
                    if (other_side == 1 || (other_side == side && reach > other)) {
                        skip = 1;
                    }
                }
            } else {
                distance /= 5.0;
            }
        } else {
            NuVecRotateY(&delta, &delta, 0x8000 - angle);
            side = 1;
            delta.y = 0.0f;
        }
        if ((wanted == NULL || *wanted == 0 || side == *wanted) && !skip && distance < best_distance) {
            best = blowup;
            best_distance = distance;
            best_side = side;
        }
    }
    if (wanted != NULL && *wanted == 0) {
        *wanted = best_side;
    }
    return best;
}

// The nearest object to hit from the rail.
static GameObject_s *FUN_0050fd50(GameObject_s *obj, f32 range, f32 extra, i32 any, i32 opponents, i32 kind, i32 *wanted) {
    f32 range_sqr = range * range;
    i32 forced = g_unk009c4678;
    g_unk009c4678 = 0;
    u16 heading;
    if (obj->p112c->input_magnitude > 0.0f) {
        heading = GamePad_InputAngle(obj, (GAMEPAD_s *)obj->p112c);
    } else {
        heading = obj->facing_angle;
    }
    nuvec_s forward;
    NuVecRotateY(&forward, &v001, heading);
    GameObject_s *best = NULL;
    i32 best_down = 0;
    f32 best_distance = 100000000.0f;
    GameObject_s *target = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, target++) {
        i32 active = (obj->flags1fc >> 7) & 1;
        if (!active && obj->p374 != NULL && obj->p374->object != NULL) {
            i = HIGHGAMEOBJECT;
            target = obj->p374->object;
        }
        if (target == obj || (target->flags1fc & 1) == 0 || (target->flags1fc & 0x1000) == 0 || target->b257 != 0 ||
            obj->collision_max.y < target->collision_min.y) {
            continue;
        }
        switch (kind) {
            case 2:
                if (target->b24c == -1) {
                    continue;
                }
                break;
            case 1:
                if (target->b24c != -1) {
                    continue;
                }
                break;
        }
        i8 context = target->b9db;
        if (context == 0x17) {
            if (target->current_hp == 0 || (target->p54->p24->flags13c & 0x40) != 0) {
                continue;
            }
        }
        if ((CInfo[context].flags & 0x8000) != 0 || context == 0x3b || context == 0x39 || context == 0x3c) {
            continue;
        }
        if (target->b9db == 0 && (target->b9df == 4 || target->b9df == 3)) {
            continue;
        }
        if (context == 0xe || context == 0xd || context == 0x47 || context == 0x35 || context == 0x46 || context == 0x6b ||
            context == 0x6c) {
            continue;
        }
        if ((target->p54->p24->flags13c & 0x8000) != 0 || (obj->p1158 != NULL && target == obj->p1158)) {
            continue;
        }
        if ((obj->flags1f8 & 0x10000) == 0 && (target->flags1f8 & 0x10000) == 0 && !active &&
            ((obj->flags1f8 ^ target->flags1f8) & 5) == 0) {
            continue;
        }
        i32 id = Rail_GetRailId(WORLD->rail_sys, obj);
        if (id != -1) {
            RAILCREATURE_s *rail = &WORLD->rail_sys->creatures[id];
            i32 side;
            FUN_0050f7a0(&obj->v80, &target->v80, rail->spline, obj->radius, NULL, &side);
            if (side != 1) {
                if (rail->spline == g_unk009c9ca4) {
                    i32 other_side;
                    FUN_0050f7a0(&obj->v80, &target->v80, g_unk009c9ca8, obj->radius, NULL, &other_side);
                } else if (rail->spline == g_unk009c9ca8) {
                    i32 other_side;
                    FUN_0050f7a0(&obj->v80, &target->v80, g_unk009c9ca4, obj->radius, NULL, &other_side);
                }
            }
            if (wanted != NULL && *wanted != side) {
                continue;
            }
        }
        if (opponents != 0) {
            if (target->b9db == 0x5f || target->b9db == 0x60) {
                continue;
            }
            if (target->b9db == 0x5a && !(obj->b1fc & 0x80)) {
                continue;
            }
            if (target->b9db == 0x17 && target->hitpoints == 0) {
                continue;
            }
            if (obj->b24c != -1) {
                if (!(obj->b1fc & 0x80) && target->b24c != -1) {
                    continue;
                }
                if (target->b24c != -1) {
                    if (((obj->flags1f8 ^ target->flags1f8) & 1) == 0 && (obj->p374 != NULL || target->p374 != NULL)) {
                        continue;
                    }
                    if (g_unk00935584 == 0 && (obj->flags1414 & 0x1000) == 0 && (target->flags1414 & 0x1000) != 0 &&
                        obj->type15b0 != g_unk009087b8) {
                        i32 move = FUN_0060bd60(obj, target, 0);
                        if (move == -1 || FUN_0060bc20(move, 1) == 0) {
                            continue;
                        }
                    }
                } else if (target->f135c == 0.0f && !(*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x1000000) &&
                           (target->flags1f8 & 0x10005) == 0) {
                    continue;
                }
            }
            if ((target->p54->model_flags & 0x2000) != 0) {
                continue;
            }
        }
        if (!(any != 0 && (forced != 0 || obj->p374 == NULL || opponents != 0)) && (target->flags1f8 & 1) == 0) {
            continue;
        }
        nuvec_s delta;
        f32 distance = NuVecDistSqr(&target->position, &obj->position, &delta);
        if (!(distance < range_sqr)) {
            continue;
        }
        if (opponents != 1 && forward.x * delta.x + forward.z * delta.z < 0.0) {
            continue;
        }
        if (extra > 0.0f) {
            f32 reach = target->radius + obj->radius + extra;
            reach *= reach;
            if (distance >= reach) {
                continue;
            }
        }
        i32 down;
        down = 0;
        if (target->b9db == 0x5a && target->b9d9 == 0) {
            down = 1;
        }
        if (best != NULL) {
            if (best_down == 0 && down) {
                continue;
            }
            if ((best_down == 0 || down) && !(distance < best_distance)) {
                continue;
            }
        }
        best = target;
        best_down = down;
        best_distance = distance;
    }
    return best;
}

// Whether the target is in reach, on the side the object swings to.
i32 FUN_00510480(GameObject_s *obj, GameObject_s *target, f32 extra) {
    nuvec_s delta;
    nuvec_s forward;
    f32 distance;
    f32 dot;
    f32 reach;
    if (obj->force_target == NULL) {
        return 0;
    }
    NuVecRotateY(&forward, &v001, obj->u246);
    distance = NuVecDistSqr(&target->position, &obj->position, &delta);
    dot = forward.x * delta.x + forward.z * delta.z;
    if ((!obj->facing_reversed && dot >= 0.0f) || (obj->facing_reversed && dot <= 0.0f)) {
        reach = target->radius + obj->radius;
        reach += extra;
        reach *= 3.0f;
        reach *= reach;
        if (distance < reach) {
            return 1;
        }
    }
    return 0;
}

// Shows the button to press over the object.
void FUN_005105b0(GameObject_s *obj) {
    char text[8];
    nuvec_s position;
    ADDGAMEMSG_s message;
    f32 amount;
    u16 phase;
    u8 index;
    NuStrCpy(text, g_unk00909960);
    position = obj->upper_position;
    index = obj->b259;
    amount = obj->radius * 0.05f;
    index &= 7;
    phase = (u16)(index << 13);
    position.x = NuSinApprox_0050e380((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) + phase) * amount + position.x;
    position.y =
        amount * 0.75 * NuSinApprox_0050e380((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) / 1.174f * 65536.0) + phase) + position.y;
    position.z = NuSinApprox_0050e380((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) / 1.259f * 65536.0) + phase) * amount + position.z;
    message = AddGameMsg_Default;
    message.scale = 1.0f;
    message.text = text;
    message.position = &position;
    message.alpha =
        (u8)(i32)(NuSinApprox_0050e380((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 24.0 + 104.0);
    message.flags = 0x1083;
    message.b4f = 4;
    AddGameMsg(&message);
}

i32 FUN_005108c0(HINT *hint) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (world->current_level == g_unk009c38e4 || world->current_level == g_unk009c38e8) {
        i32 count;
        i32 i;
        if (*(i16 *)hint == 0x3b6) {
            return 1;
        }
        if (*(i16 *)hint == 0x3b7) {
            count = world->current_level != g_unk009c38e4 ? 5 : 3;
            if (Player[0] != NULL && (Player[0]->b1fc & 0x80) && Player[0]->blowup_target != NULL) {
                for (i = 0; i < count; i++) {
                    if ((GIZMOBLOWUP_s *)Player[0]->blowup_target == LevBlowUp[i]) {
                        return 1;
                    }
                }
            }
            if (Player[1] != NULL && (Player[1]->b1fc & 0x80) && Player[1]->blowup_target != NULL) {
                for (i = 0; i < count; i++) {
                    if ((GIZMOBLOWUP_s *)Player[1]->blowup_target == LevBlowUp[i]) {
                        return 1;
                    }
                }
            }
            for (i = 0; i < count; i++) {
                if (LevBlowUp[i]->output_flags & 1) {
                    Unk_005f8400((Unk005f8400View *)hint);
                }
            }
        }
    }
    return 0;
}

void Unk_005109e0(void) {
}

void FUN_005109f0(WORLDINFO_s *world) {
    GameObject_s *driver_1 = NULL;
    GameObject_s *driver_2 = NULL;
    GameObject_s *passenger = NULL;
    GameObject_s *swap;
    i32 i;
    g_unk009c9c2c = 0.0f;
    g_unk009c9ca4 = NULL;
    g_unk009c9ca8 = NULL;
    if (!FreePlay) {
        for (i = 0; i < 8; i++) {
            if (Player[i] != NULL) {
                if (Player[i]->type15b0 == g_unk009089f0) {
                    driver_1 = Player[i];
                } else if (Player[i]->type15b0 == g_unk00908a4c) {
                    driver_2 = Player[i];
                } else if (Player[i]->type15b0 == g_unk00908a7c) {
                    passenger = Player[i];
                }
            }
        }
        if (Player[0] != NULL && (Player[0]->b1fc & 0x80) && Player[0]->type15b0 == g_unk00908a7c) {
            if (Player[1] != NULL && Player[1]->type15b0 == g_unk00908a4c) {
                NewPlayerCharacter(Player[0], g_unk009089f0, Player[0]->type15b0, 1);
                NewPlayerCharacter(driver_1, g_unk00908a7c, g_unk009089f0, 1);
                RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
                swap = driver_1;
                driver_1 = passenger;
                passenger = swap;
            } else {
                NewPlayerCharacter(Player[0], g_unk00908a4c, Player[0]->type15b0, 1);
                NewPlayerCharacter(driver_2, g_unk00908a7c, g_unk00908a4c, 1);
                RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
                swap = driver_2;
                driver_2 = passenger;
                passenger = swap;
            }
        } else if (Player[1] != NULL && (Player[1]->b1fc & 0x80) && Player[1]->type15b0 == g_unk00908a7c) {
            if (Player[0] != NULL && Player[0]->type15b0 == g_unk00908a4c) {
                NewPlayerCharacter(Player[1], g_unk009089f0, Player[1]->type15b0, 1);
                NewPlayerCharacter(driver_1, g_unk00908a7c, g_unk009089f0, 1);
                RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
                swap = driver_1;
                driver_1 = passenger;
                passenger = swap;
            } else {
                NewPlayerCharacter(Player[1], g_unk00908a4c, Player[1]->type15b0, 1);
                NewPlayerCharacter(driver_2, g_unk00908a7c, g_unk00908a4c, 1);
                RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
                swap = driver_2;
                driver_2 = passenger;
                passenger = swap;
            }
        }
    } else {
        driver_1 = Player[0];
        driver_2 = Player[1];
    }
    for (i = 0; i < 8; i++) {
        if (Player[i] != NULL) {
            g_unk009c9cbc[i] = Player[i]->type15b0;
        } else {
            g_unk009c9cbc[i] = -1;
        }
    }
    RailSys_CreateRailCreature(world->rail_sys, driver_1, -1);
    RailSys_CreateRailCreature(world->rail_sys, driver_2, passenger != NULL ? passenger->type15b0 : -1);
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "SpawnADead", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "SpawnBDead", NULL);
    LevAIMessage[2] = CheckGizAIMessage(gizaimessagesys, "SpawnCDead", NULL);
    LevGizmo[0] = GizmoFindByName(world->gizmoSys2b0c, gizmopickup_typeid, "MPUP_AI");
    LevGizmo[1] = GizmoFindByName(world->gizmoSys2b0c, giztimer_gizmotype_id, "Giztimer_3");
    LevGizmo[2] = GizmoFindByName(world->gizmoSys2b0c, giztimer_gizmotype_id, "Giztimer_1");
    LevGizmo[3] = GizmoFindByName(world->gizmoSys2b0c, giztimer_gizmotype_id, "Giztimer_5");
    LevGizObst[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle10");
    LevGizObst[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle5");
    LevGizObst[2] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle6");
    LevGizObst[3] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle7");
    LevBlowUp[0] = GizmoBlowUp_FindByName(world, "dummy_signal1");
    LevBlowUp[1] = GizmoBlowUp_FindByName(world, "dummy_signal2");
    LevBlowUp[2] = GizmoBlowUp_FindByName(world, "dummy_signal3");
    NuSpecialFind(world->scn140, &LevHSpecial[0], "Icon_Green", 0);
    NuSpecialFind(world->scn140, &LevHSpecial[1], "Icon_Red", 0);
}

static i32 Side_005110d0(i32 *side) {
    if (side[0] == 3 && side[1] == 3) {
        return 3;
    }
    if (side[0] == 2 && side[1] == 2) {
        return 2;
    }
    if ((side[0] == 3 && side[1] == 0) || (side[0] == 0 && side[1] == 3)) {
        return 3;
    }
    if ((side[0] == 2 && side[1] == 0) || (side[0] == 0 && side[1] == 2)) {
        return 2;
    }
    return 0;
}

void FUN_005110d0(WORLDINFO_s *world) {
    i32 count = 0;
    i32 i;
    i32 p;
    GameObject_s *rider;
    nuvec_s position;
    i32 index;
    g_unk009c9c2c -= FRAMETIME;
    LookAtBoth = 1;
    if (g_unk009c9c2c < 0.0f) {
        g_unk009c9c2c = 0.0f;
    }
    if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 1.0f) {
        LevAIMessage[0]->value += 1.0f;
        if (LevAIMessage[0]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[1]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[2]->value > 0.0f) {
            count++;
        }
        AddGameMsgCount(NULL, count, 3, 0xdc, 0xa5, 0x20, 0.75f);
    }
    if (LevAIMessage[1] != NULL && LevAIMessage[1]->value == 1.0f) {
        LevAIMessage[1]->value += 1.0f;
        if (LevAIMessage[0]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[1]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[2]->value > 0.0f) {
            count++;
        }
        AddGameMsgCount(NULL, count, 3, 0xdc, 0xa5, 0x20, 0.75f);
    }
    if (LevAIMessage[2] != NULL && LevAIMessage[2]->value == 1.0f) {
        LevAIMessage[2]->value += 1.0f;
        if (LevAIMessage[0]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[1]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[2]->value > 0.0f) {
            count++;
        }
        AddGameMsgCount(NULL, count, 3, 0xdc, 0xa5, 0x20, 0.75f);
    }
    if (count == 3) {
        Players_AveragePos((nuvec_s *)((u8 *)LevGizmo[0]->object + 8), NULL);
        GizmoActivate(world->gizmoSys2b0c, LevGizmo[0], 1, 1);
        LevAIMessage[0]->value = -1.0f;
        LevAIMessage[1]->value = -1.0f;
        LevAIMessage[2]->value = -1.0f;
    }
    f32 speed = 1000000000.0f;
    f32 nearest = 1000000000.0f;
    i32 side[2] = {0, 0};
    for (i = 0; i < 3; i++) {
        if (LevBlowUp[i] != NULL && !(LevBlowUp[i]->output_flags & 1)) {
            for (p = 0; p < 2; p++) {
                if (Player[p] != NULL) {
                    i32 id = Rail_GetRailId(world->rail_sys, Player[p]);
                    if (id != -1) {
                        RAILCREATURE_s *rail = &world->rail_sys->creatures[id];
                        SPLINEPOS_s far_place;
                        SPLINEPOS_s near_place;
                        SPLINEPOS_s middle_place;
                        SPLINEPOS_s goal;
                        SPLINEPOS_s place;
                        f32 distance;
                        Unk005a22f0(&Player[p]->position, &place, rail->spline, 1, -1, -1);
                        Unk005a22f0(&LevBlowUp[i]->mid_position, &goal, rail->spline, 1, -1, -1);
                        if (place.along < goal.along) {
                            near_place = place;
                            middle_place = place;
                            far_place = place;
                            MoveSplinePosition(&near_place, NuVecMag(&Player[p]->v13a4));
                            MoveSplinePosition(&middle_place, NuVecMag(&Player[p]->v13a4) * 3.0f);
                            MoveSplinePosition(&far_place, NuVecMag(&Player[p]->v13a4) * 6.0f);
                            if (near_place.along > goal.along) {
                                distance = goal.along - place.along;
                                if (distance < nearest + 0.1f) {
                                    if (distance < nearest) {
                                        nearest = distance;
                                    }
                                    if (speed > 0.1f) {
                                        speed = 0.1f;
                                    }
                                    FUN_0050f7a0(NULL, &LevBlowUp[i]->mid_position, rail->spline, 0.0f, NULL, &side[p]);
                                }
                            } else if (middle_place.along > goal.along) {
                                distance = goal.along - place.along;
                                if (distance < nearest + 0.1f) {
                                    if (distance < nearest) {
                                        nearest = distance;
                                    }
                                    if (speed > 0.3f) {
                                        speed = 0.3f;
                                    }
                                    FUN_0050f7a0(NULL, &LevBlowUp[i]->mid_position, rail->spline, 0.0f, NULL, &side[p]);
                                }
                            } else if (far_place.along > goal.along) {
                                distance = goal.along - place.along;
                                if (distance < nearest + 0.1f) {
                                    if (distance < nearest) {
                                        nearest = distance;
                                    }
                                    if (speed > 1.0f) {
                                        speed = 1.0f;
                                    }
                                    FUN_0050f7a0(NULL, &LevBlowUp[i]->mid_position, rail->spline, 0.0f, NULL, &side[p]);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (speed == 1000000000.0f) {
        return;
    }
    i32 which = Side_005110d0(side);
    if (which == 3) {
        rider = &Obj[world->rail_sys->creatures[1].object];
        position = rider->v8c;
        // Filler: a loop that never runs takes the address of position, which keeps its stack slot and the copy. The original is
        // not known.
        for (p = 0; p < 0; p++) {
            NuVecAdd(&position, &position, &position);
        }
        if (rider == Player[0]) {
            if (Player[0] != NULL && (Player[0]->b1fc & 0x80)) {
                return;
            }
            index = 1;
        } else if (rider == Player[1]) {
            if (Player[1] != NULL && (Player[1]->b1fc & 0x80)) {
                return;
            }
            index = 0;
        } else {
            return;
        }
        g_unk009c9c2c += FRAMETIME * 2.0f;
        if (g_unk009c9c2c > 0.5f) {
            FUN_005105b0(Player[index]);
            if (g_unk009c9c2c > 1.0f) {
                g_unk009c9c2c = 1.0f;
            }
        }
    } else if (which == 2) {
        rider = &Obj[world->rail_sys->creatures[0].object];
        position = rider->v8c;
        if (rider == Player[0]) {
            if (Player[0] != NULL && (Player[0]->b1fc & 0x80)) {
                return;
            }
            index = 1;
        } else if (rider == Player[1]) {
            if (Player[1] != NULL && (Player[1]->b1fc & 0x80)) {
                return;
            }
            index = 0;
        } else {
            return;
        }
        g_unk009c9c2c += FRAMETIME * 2.0f;
        if (g_unk009c9c2c > 0.5f) {
            FUN_005105b0(Player[index]);
            if (g_unk009c9c2c > 1.0f) {
                g_unk009c9c2c = 1.0f;
            }
        }
    } else {
        return;
    }
}

// The arrows over the signals: green above the ones to shoot, red below.
void FUN_00511980(void) {
    i32 i;
    for (i = 0; i < 3; i++) {
        if (LevBlowUp[i] != NULL) {
            nuvec_s scale;
            numtx_s m;
            f32 direction;
            scale.z = scale.y = scale.x = g_unk0091cd48;
            direction = (i & 1) ? 1.0f : -1.0f;
            NuMtxSetRotationZ(&m,
                              (i32)((((i & 3) << 14) - (u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0f * 65536.0)) * direction));
            NuMtxMulR(&m, &m, (numtx_s *)((u8 *)GameCam + 0xb8));
            NuMtxScale(&m, &scale);
            NuMtxTranslate(&m, &LevBlowUp[i]->mid_position);
            if (WORLD->lev_objs[249].active) {
                NuSpecialDrawAt(&WORLD->lev_objs[249].special, &m);
            }
            if (WORLD->lev_objs[250].active) {
                NuSpecialDrawAt(&WORLD->lev_objs[250].special, &m);
            }
        }
    }
}

void FUN_00511b30(void) {
    u8 found[3] = {0, 0, 0};
    f32 alphas[3] = {1.0f, 1.0f, 1.0f};
    i16 ids[3] = {-1, -1, -1};
    i32 blink_1 = 0;
    i32 blink_2 = 0;
    i32 blink_3 = 0;
    if (LevGizObst[0] != NULL && LevGizObst[0]->parts->state != 0) {
        memset(found, 1, sizeof(found));
    } else {
        if (LevGizmo[1] != NULL) {
            if (*(f32 *)LevGizmo[1]->object < 5.0f) {
                if (GameTimer.time_elapsed_mod_seconds < 0.25f ||
                    (GameTimer.time_elapsed_mod_seconds > 0.5f && GameTimer.time_elapsed_mod_seconds < 0.75f)) {
                    blink_1 = 1;
                }
            }
        }
        if (LevGizmo[2] != NULL) {
            if (*(f32 *)LevGizmo[2]->object < 5.0f) {
                if (GameTimer.time_elapsed_mod_seconds < 0.25f ||
                    (GameTimer.time_elapsed_mod_seconds > 0.5f && GameTimer.time_elapsed_mod_seconds < 0.75f)) {
                    blink_2 = 1;
                }
            }
        }
        if (LevGizmo[3] != NULL) {
            if (*(f32 *)LevGizmo[3]->object < 5.0f) {
                if (GameTimer.time_elapsed_mod_seconds < 0.25f ||
                    (GameTimer.time_elapsed_mod_seconds > 0.5f && GameTimer.time_elapsed_mod_seconds < 0.75f)) {
                    blink_3 = 1;
                }
            }
        }
        if (LevGizObst[1] == NULL || (LevGizObst[1]->parts->state == 2 && !blink_1)) {
            found[0] = 1;
        }
        if (LevGizObst[2] == NULL || (LevGizObst[2]->parts->state == 2 && !blink_2)) {
            found[1] = 1;
        }
        if (LevGizObst[3] == NULL || (LevGizObst[3]->parts->state == 2 && !blink_3)) {
            found[2] = 1;
        }
    }
    FUN_004e1a20(ids, found, alphas, 3, &LevHSpecial[1], &LevHSpecial[0]);
}

// Gives the players their own characters back.
void FUN_00511d80(void) {
    i32 i;
    for (i = 0; i < 8; i++) {
        if (g_unk009c9cbc[i] != -1) {
            NewPlayerCharacter(Player[i], g_unk009c9cbc[i], Player[i]->type15b0, 1);
        }
    }
}

void Unk_00511dc0(void) {
}

void FUN_00511dd0(WORLDINFO_s *world) {
    GameObject_s *driver_1 = NULL;
    GameObject_s *driver_2 = NULL;
    GameObject_s *passenger = NULL;
    GameObject_s *swap;
    i32 i;
    g_unk009c9c2c = 0.0f;
    g_unk009c9ca4 = NULL;
    g_unk009c9ca8 = NULL;
    if (!FreePlay) {
        for (i = 0; i < 8; i++) {
            if (Player[i] != NULL) {
                if (Player[i]->type15b0 == g_unk009089f0) {
                    driver_1 = Player[i];
                } else if (Player[i]->type15b0 == g_unk00908a4c) {
                    driver_2 = Player[i];
                } else if (Player[i]->type15b0 == g_unk00908a7c) {
                    passenger = Player[i];
                }
            }
        }
        if (Player[0] != NULL && (Player[0]->b1fc & 0x80) && Player[0]->type15b0 == g_unk00908a7c) {
            if (Player[1] != NULL && Player[1]->type15b0 == g_unk00908a4c) {
                NewPlayerCharacter(Player[0], g_unk009089f0, Player[0]->type15b0, 1);
                NewPlayerCharacter(driver_1, g_unk00908a7c, g_unk009089f0, 1);
                RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
                swap = driver_1;
                driver_1 = passenger;
                passenger = swap;
            } else {
                NewPlayerCharacter(Player[0], g_unk00908a4c, Player[0]->type15b0, 1);
                NewPlayerCharacter(driver_2, g_unk00908a7c, g_unk00908a4c, 1);
                RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
                swap = driver_2;
                driver_2 = passenger;
                passenger = swap;
            }
        } else if (Player[1] != NULL && (Player[1]->b1fc & 0x80) && Player[1]->type15b0 == g_unk00908a7c) {
            if (Player[0] != NULL && Player[0]->type15b0 == g_unk00908a4c) {
                NewPlayerCharacter(Player[1], g_unk009089f0, Player[1]->type15b0, 1);
                NewPlayerCharacter(driver_1, g_unk00908a7c, g_unk009089f0, 1);
                RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
                swap = driver_1;
                driver_1 = passenger;
                passenger = swap;
            } else {
                NewPlayerCharacter(Player[1], g_unk00908a4c, Player[1]->type15b0, 1);
                NewPlayerCharacter(driver_2, g_unk00908a7c, g_unk00908a4c, 1);
                RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1, Player[1] != NULL ? Player[1]->type15b0 : -1);
                swap = driver_2;
                driver_2 = passenger;
                passenger = swap;
            }
        }
    } else {
        driver_1 = Player[0];
        driver_2 = Player[1];
    }
    for (i = 0; i < 8; i++) {
        if (Player[i] != NULL) {
            g_unk009c9cbc[i] = Player[i]->type15b0;
        } else {
            g_unk009c9cbc[i] = -1;
        }
    }
    RailSys_CreateRailCreature(world->rail_sys, driver_1, -1);
    RailSys_CreateRailCreature(world->rail_sys, driver_2, passenger != NULL ? passenger->type15b0 : -1);
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "C_SpawnADead", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "C_SpawnBDead", NULL);
    LevAIMessage[2] = CheckGizAIMessage(gizaimessagesys, "C_SpawnCDead", NULL);
    LevGizmo[0] = GizmoFindByName(world->gizmoSys2b0c, gizmopickup_typeid, "MPUP_AI");
    LevGizmo[1] = GizmoFindByName(world->gizmoSys2b0c, giztimer_gizmotype_id, "Giztimer_7");
    LevGizmo[2] = GizmoFindByName(world->gizmoSys2b0c, giztimer_gizmotype_id, "Giztimer_6");
    LevGizmo[3] = GizmoFindByName(world->gizmoSys2b0c, giztimer_gizmotype_id, "Giztimer_9");
    LevGizmo[4] = GizmoFindByName(world->gizmoSys2b0c, giztimer_gizmotype_id, "Giztimer_5");
    LevGizmo[5] = GizmoFindByName(world->gizmoSys2b0c, giztimer_gizmotype_id, "Giztimer_8");
    LevGizObst[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle24");
    LevGizObst[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle3");
    LevGizObst[2] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle4");
    LevGizObst[3] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle5");
    LevGizObst[4] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle17");
    LevGizObst[5] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle18");
    NuSpecialFind(world->scn140, &LevHSpecial[0], "Icon_Green", 0);
    NuSpecialFind(world->scn140, &LevHSpecial[1], "Icon_Red", 0);
    if (NuSpecialExistsFn(&LevHSpecial[2])) {
        NuSpecialSetVisibility(&LevHSpecial[2], 0);
    }
    LevBlowUp[0] = GizmoBlowUp_FindByName(world, "dummy_signal1");
    LevBlowUp[1] = GizmoBlowUp_FindByName(world, "dummy_signal2");
    LevBlowUp[2] = GizmoBlowUp_FindByName(world, "dummy_signal3");
    LevBlowUp[3] = GizmoBlowUp_FindByName(world, "dummy_signal6");
    LevBlowUp[4] = GizmoBlowUp_FindByName(world, "dummy_signal7");
}

void FUN_00512580(WORLDINFO_s *world) {
    i32 count = 0;
    i32 i;
    i32 p;
    GameObject_s *rider;
    nuvec_s position;
    i32 index;
    g_unk009c9c2c -= FRAMETIME;
    LookAtBoth = 1;
    if (g_unk009c9c2c < 0.0f) {
        g_unk009c9c2c = 0.0f;
    }
    if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 1.0f) {
        LevAIMessage[0]->value += 1.0f;
        if (LevAIMessage[0]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[1]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[2]->value > 0.0f) {
            count++;
        }
        AddGameMsgCount(NULL, count, 3, 0xdc, 0xa5, 0x20, 0.75f);
    }
    if (LevAIMessage[1] != NULL && LevAIMessage[1]->value == 1.0f) {
        LevAIMessage[1]->value += 1.0f;
        if (LevAIMessage[0]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[1]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[2]->value > 0.0f) {
            count++;
        }
        AddGameMsgCount(NULL, count, 3, 0xdc, 0xa5, 0x20, 0.75f);
    }
    if (LevAIMessage[2] != NULL && LevAIMessage[2]->value == 1.0f) {
        LevAIMessage[2]->value += 1.0f;
        if (LevAIMessage[0]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[1]->value > 0.0f) {
            count++;
        }
        if (LevAIMessage[2]->value > 0.0f) {
            count++;
        }
        AddGameMsgCount(NULL, count, 3, 0xdc, 0xa5, 0x20, 0.75f);
    }
    if (count == 3) {
        Players_AveragePos((nuvec_s *)((u8 *)LevGizmo[0]->object + 8), NULL);
        GizmoActivate(world->gizmoSys2b0c, LevGizmo[0], 1, 1);
        LevAIMessage[0]->value = -1.0f;
        LevAIMessage[1]->value = -1.0f;
        LevAIMessage[2]->value = -1.0f;
    }
    f32 speed = 1000000000.0f;
    f32 nearest = 1000000000.0f;
    i32 side[2] = {0, 0};
    for (i = 0; i < 5; i++) {
        if (LevBlowUp[i] != NULL && !(LevBlowUp[i]->output_flags & 1)) {
            for (p = 0; p < 2; p++) {
                if (Player[p] != NULL) {
                    i32 id = Rail_GetRailId(world->rail_sys, Player[p]);
                    if (id != -1) {
                        RAILCREATURE_s *rail = &world->rail_sys->creatures[id];
                        SPLINEPOS_s far_place;
                        SPLINEPOS_s near_place;
                        SPLINEPOS_s middle_place;
                        SPLINEPOS_s goal;
                        SPLINEPOS_s place;
                        f32 distance;
                        Unk005a22f0(&Player[p]->position, &place, rail->spline, 1, -1, -1);
                        Unk005a22f0(&LevBlowUp[i]->mid_position, &goal, rail->spline, 1, -1, -1);
                        if (place.along < goal.along) {
                            near_place = place;
                            middle_place = place;
                            far_place = place;
                            MoveSplinePosition(&near_place, NuVecMag(&Player[p]->v13a4) * 0.5f);
                            MoveSplinePosition(&middle_place, NuVecMag(&Player[p]->v13a4));
                            MoveSplinePosition(&far_place, NuVecMag(&Player[p]->v13a4) * 2.0f);
                            if (near_place.along > goal.along) {
                                distance = goal.along - place.along;
                                if (distance < nearest + 0.1f) {
                                    if (distance < nearest) {
                                        nearest = distance;
                                    }
                                    if (speed > 0.1f) {
                                        speed = 0.1f;
                                    }
                                    FUN_0050f7a0(NULL, &LevBlowUp[i]->mid_position, rail->spline, 0.0f, NULL, &side[p]);
                                }
                            } else if (middle_place.along > goal.along) {
                                distance = goal.along - place.along;
                                if (distance < nearest + 0.1f) {
                                    if (distance < nearest) {
                                        nearest = distance;
                                    }
                                    if (speed > 0.3f) {
                                        speed = 0.3f;
                                    }
                                    FUN_0050f7a0(NULL, &LevBlowUp[i]->mid_position, rail->spline, 0.0f, NULL, &side[p]);
                                }
                            } else if (far_place.along > goal.along) {
                                distance = goal.along - place.along;
                                if (distance < nearest + 0.1f) {
                                    if (distance < nearest) {
                                        nearest = distance;
                                    }
                                    if (speed > 1.0f) {
                                        speed = 1.0f;
                                    }
                                    FUN_0050f7a0(NULL, &LevBlowUp[i]->mid_position, rail->spline, 0.0f, NULL, &side[p]);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (speed == 1000000000.0f) {
        return;
    }
    i32 which = Side_005110d0(side);
    if (which == 3) {
        rider = &Obj[world->rail_sys->creatures[1].object];
        position = rider->v8c;
        // Filler: a loop that never runs takes the address of position, which keeps its stack slot and the copy. The original is
        // not known.
        for (p = 0; p < 0; p++) {
            NuVecAdd(&position, &position, &position);
        }
        if (rider == Player[0]) {
            if (Player[0] != NULL && (Player[0]->b1fc & 0x80)) {
                return;
            }
            index = 1;
        } else if (rider == Player[1]) {
            if (Player[1] != NULL && (Player[1]->b1fc & 0x80)) {
                return;
            }
            index = 0;
        } else {
            return;
        }
        g_unk009c9c2c += FRAMETIME * 2.0f;
        if (g_unk009c9c2c > 0.5f) {
            FUN_005105b0(Player[index]);
            if (g_unk009c9c2c > 1.0f) {
                g_unk009c9c2c = 1.0f;
            }
        }
    } else if (which == 2) {
        rider = &Obj[world->rail_sys->creatures[0].object];
        position = rider->v8c;
        if (rider == Player[0]) {
            if (Player[0] != NULL && (Player[0]->b1fc & 0x80)) {
                return;
            }
            index = 1;
        } else if (rider == Player[1]) {
            if (Player[1] != NULL && (Player[1]->b1fc & 0x80)) {
                return;
            }
            index = 0;
        } else {
            return;
        }
        g_unk009c9c2c += FRAMETIME * 2.0f;
        if (g_unk009c9c2c > 0.5f) {
            FUN_005105b0(Player[index]);
            if (g_unk009c9c2c > 1.0f) {
                g_unk009c9c2c = 1.0f;
            }
        }
    } else {
        return;
    }
}

// The arrows over the signals: green above the ones to shoot, red below.
void FUN_00512e30(void) {
    i32 i;
    for (i = 0; i < 5; i++) {
        if (LevBlowUp[i] != NULL) {
            nuvec_s scale;
            numtx_s m;
            f32 direction;
            scale.z = scale.y = scale.x = g_unk0091cd4c;
            direction = (i & 1) ? 1.0f : -1.0f;
            NuMtxSetRotationZ(&m,
                              (i32)((((i & 3) << 14) - (u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0f * 65536.0)) * direction));
            NuMtxMulR(&m, &m, (numtx_s *)((u8 *)GameCam + 0xb8));
            NuMtxScale(&m, &scale);
            NuMtxTranslate(&m, &LevBlowUp[i]->mid_position);
            if (WORLD->lev_objs[249].active) {
                NuSpecialDrawAt(&WORLD->lev_objs[249].special, &m);
            }
            if (WORLD->lev_objs[250].active) {
                NuSpecialDrawAt(&WORLD->lev_objs[250].special, &m);
            }
        }
    }
}

void FUN_00512fe0(void) {
    i32 blink[5] = {0, 0, 0, 0, 0};
    u8 found[5] = {0, 0, 0, 0, 0};
    f32 alphas[5] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    i16 ids[5] = {-1, -1, -1, -1, -1};
    i32 i;
    if (LevGizObst[0] != NULL && LevGizObst[0]->parts->state != 0) {
        memset(found, 1, sizeof(found));
    } else {
        for (i = 0; i < 5; i++) {
            if (LevGizmo[1 + i] != NULL && *(f32 *)LevGizmo[1 + i]->object < 5.0f &&
                (GameTimer.time_elapsed_mod_seconds < 0.25f ||
                 (GameTimer.time_elapsed_mod_seconds > 0.5f && GameTimer.time_elapsed_mod_seconds < 0.75f))) {
                blink[i] = 1;
            }
            if (LevGizObst[1 + i] == NULL || (LevGizObst[1 + i]->parts->state == 2 && !blink[i])) {
                found[i] = 1;
            }
        }
    }
    FUN_004e1a20(ids, found, alphas, 5, &LevHSpecial[1], &LevHSpecial[0]);
}

// Gives the players their own characters back.
void FUN_00513190(void) {
    i32 i;
    for (i = 0; i < 8; i++) {
        if (g_unk009c9cbc[i] != -1) {
            NewPlayerCharacter(Player[i], g_unk009c9cbc[i], Player[i]->type15b0, 1);
        }
    }
}

void FUN_005131d0(WORLDINFO_s *world) {
    i32 ix;
    memset(&g_unk009c9c38, 0, sizeof(g_unk009c9c38));
    g_unk009c9c38.thugs[0] = GetNamedGameObject(world->aiSys2bf8, "shanghai_hoo_1");
    g_unk009c9c38.thugs[1] = GetNamedGameObject(world->aiSys2bf8, "shanghai_hoo_2");
    g_unk009c9c38.thugs[2] = GetNamedGameObject(world->aiSys2bf8, "shanghai_hoo_3");
    g_unk009c9c38.thugs[3] = GetNamedGameObject(world->aiSys2bf8, "shanghai_hoo_4");
    g_unk009c9c38.messages[0] = CheckGizAIMessage(gizaimessagesys, "vial_goon1_phase", NULL);
    g_unk009c9c38.messages[1] = CheckGizAIMessage(gizaimessagesys, "vial_goon2_phase", NULL);
    g_unk009c9c38.messages[2] = CheckGizAIMessage(gizaimessagesys, "vial_goon3_phase", NULL);
    g_unk009c9c38.messages[3] = CheckGizAIMessage(gizaimessagesys, "vial_goon4_phase", NULL);
    g_unk009c9c38.messages[3]->value = 1.0f;
    g_unk009c9c38.alphas[0] = 1.0f;
    g_unk009c9c38.alphas[1] = 1.0f;
    g_unk009c9c38.alphas[2] = 1.0f;
    g_unk009c9c38.alphas[3] = 1.0f;
    ix = PlayerItemType_FindIXFromName("diamond_p_up");
    if (ix != -1) {
        g_unk009c9c38.diamond = PlayerItemType_FindFromIx(ix);
    }
    ix = PlayerItemType_FindIXFromName("vial");
    if (ix != -1) {
        g_unk009c9c38.vial = PlayerItemType_FindFromIx(ix);
    }
    memset(g_unk009c9c38.ids, -1, sizeof(g_unk009c9c38.ids));
    NuSpecialFind(world->scn140, &g_unk009c9c38.icon_thug, "Icon_ShanghaiHoodlum_A", 0);
    NuSpecialFind(world->scn140, &g_unk009c9c38.icon_thug_diamond, "Icon_Shanghai_Diamond", 0);
    NuSpecialFind(world->scn140, &g_unk009c9c38.icon_diamond, "Icon_Diamond", 0);
    g_unk009c9c38.timer = 0.0f;
}

void FUN_005133d0(void) {
    i32 count = 0;
    i32 i;
    g_unk009c9c38.timer -= FRAMETIME;
    if (g_unk009c9c38.timer < 0.0f) {
        GameObject_s *talkers[8];
        for (i = 0; i < HIGHGAMEOBJECT; i++) {
            if (Obj[i].type15b0 == g_unk00908aa4 && (Obj[i].flags1fc & 0x1000) && Obj[i].b257 == 0) {
                talkers[count++] = &Obj[i];
            }
        }
        if (count > 0) {
            GameAudio_PlaySfx(0x90, &talkers[MIN((i32)(NuRandFloat() * count), count)]->v80, 0, 0);
            g_unk009c9c38.timer = NuRandFloat() * 8.0f;
        }
    }
    if (!FreePlay) {
        for (i = 0; i < 8; i++) {
            if (Player[i] != NULL && Player[i]->type15b0 == g_unk009089f4 && !(Player[i]->flags1418 & 0x8000)) {
                Hint_SetComplete(0x3b3);
            }
        }
    }
    if (g_unk009c9c38.thugs[0] != NULL && g_unk009c9c38.messages[0]->value == 3.0f) {
        g_unk009c9c38.found[2] = 1;
    }
    if (g_unk009c9c38.thugs[1] != NULL && g_unk009c9c38.messages[1]->value == 3.0f) {
        g_unk009c9c38.found[1] = 1;
    }
    if (g_unk009c9c38.thugs[2] != NULL && g_unk009c9c38.messages[2]->value == 3.0f) {
        g_unk009c9c38.found[3] = 1;
    }
    if (g_unk009c9c38.thugs[3] != NULL && g_unk009c9c38.messages[3]->value == 3.0f) {
        g_unk009c9c38.found[0] = 1;
    }
}

void FUN_00513600(WORLDINFO_s *world) {
    nuhspecial_s *vial = &g_unk009c9c38.vial->special;
    nuhspecial_s *diamond = &g_unk009c9c38.diamond->special;
    i32 i;
    for (i = 0; i < 4; i++) {
        GameObject_s *thug = g_unk009c9c38.thugs[i];
        if (thug != NULL) {
            if (g_unk009c9c38.messages[i]->value == 1.0f && thug->p54 != NULL) {
                nuvec_s position;
                ADDGAMEMSG_s message;
                DrawObjectOnCharacter(world, thug, -1, vial, ((i8 *)thug->p54->p24)[0x190], -1, (numtx_s *)thug->locator_mtx,
                                      ((u8 *)thug)[0x1520], thug->u1584, NULL, NULL, 1.0f, 1.0f, 0, NULL);
                message = AddGameMsg_Default;
                position.x = thug->v80.x;
                position.y = thug->top1528 * thug->scale + thug->position.y + 0.12f;
                position.z = thug->v80.z;
                message.position = &position;
                message.scale = MissionPlayerIconSize * 3.0f;
                message.flags = 0x10087;
                message.c8 = 0.0f;
                if (thug->b24c == 1) {
                    message.c8 += 0.002f;
                }
                message.special = &g_unk009c9c38.icon_diamond;
                message.alpha = (u8)(i32)((game_pulse * 0.3f + 0.7f) * 128.0f);
                AddGameMsg(&message);
            } else if (g_unk009c9c38.messages[i]->value == 2.0f && thug->p54 != NULL) {
                if (thug->s9d0 == 0xd3) {
                    DrawObjectOnCharacter(world, thug, -1, vial, ((i8 *)thug->p54->p24)[0x190], -1, (numtx_s *)thug->locator_mtx,
                                          ((u8 *)thug)[0x1520], thug->u1584, NULL, NULL, 1.0f, 1.0f, 0, NULL);
                    DrawObjectOnCharacter(world, thug, -1, diamond, ((i8 *)thug->p54->p24)[0x191], -1, (numtx_s *)thug->locator_mtx,
                                          ((u8 *)thug)[0x1520], thug->u1584, NULL, NULL, 1.0f, 1.0f, 0, NULL);
                }
            } else if (g_unk009c9c38.messages[i]->value == 3.0f && (thug->flags1fc & 0x1000) && i != 2 && thug->p54 != NULL) {
                DrawObjectOnCharacter(world, thug, -1, diamond, ((i8 *)thug->p54->p24)[0x190], -1, (numtx_s *)thug->locator_mtx,
                                      ((u8 *)thug)[0x1520], thug->u1584, NULL, NULL, 1.0f, 1.0f, 0, NULL);
            }
        }
    }
}

void FUN_00513980(void) {
    if (!g_unk009c9c38.found[0] || !g_unk009c9c38.found[1] || !g_unk009c9c38.found[2] || !g_unk009c9c38.found[3]) {
        FUN_004e1a20(g_unk009c9c38.ids, g_unk009c9c38.found, g_unk009c9c38.alphas, 4, &g_unk009c9c38.icon_thug,
                     &g_unk009c9c38.icon_thug_diamond);
    }
}

void FUN_005139e0(WORLDINFO_s *world) {
    g_unk009c9cac = AIPathFindLocator(world->aiSys2bf8, "forklift");
    g_unk009c9cb0 = GetNamedGameObject(world->aiSys2bf8, "forklift");
}

void FUN_00513a30(void) {
    i32 count = 0;
    i32 i;
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
        if (Obj[i].type15b0 == g_unk00908a80) {
            Obj[i].flags1414 |= 0x100;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (Player[i] != NULL) {
            if (Player[i]->type15b0 == g_unk00908a80 && !(Player[i]->b1fc & 0x80)) {
                ReleaseTakeOver(Player[i], 1);
            }
            if ((Player[i]->flags1fc & 0x1000) && Player[i]->b257 == 0) {
                i32 surface = *(i32 *)((u8 *)Player[i] + 0x8c4);
                if (surface == 0x15 || surface == 0x16) {
                    Player[i]->last_safe_position = Player[i]->v80;
                }
                if (Player[i]->b1fc & 0x80) {
                    count++;
                    if (count >= 2) {
                        return;
                    }
                    g_unk009c9cb8 = Player[i];
                }
            }
        }
    }
    if (g_unk009c9cac != NULL && g_unk009c9cb0 != NULL && g_unk009c9cb8 != NULL && g_unk009c9cb8->p1158 != NULL &&
        g_unk009c9cb8 == g_unk009c9cb0) {
        nuvec_s offset;
        g_unk009c9cac->position = *(nuvec_s *)((u8 *)g_unk009c9cb0 + 0xbf0);
        NuVecRotateY(&offset, &g_unk009caacc, g_unk009c9cb0->u246);
        NuVecAdd(&g_unk009c9cac->position, &g_unk009c9cac->position, &offset);
        g_unk009c9cac->path_info = *(AIPATHINFO *)&g_unk009c9cb0->path;
    }
}

static BugPitLevel_0064ed50 g_unk009c9cf0;

void FUN_00513c40(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end) {
    g_unk009c9cf0.FUN_0064ed50(world, buf, end, BUGPITKIND_SNAKE);
}

void FUN_00513c70(WORLDINFO_s *world) {
    g_unk009c9cf0.FUN_0064f2a0(world);
}

void FUN_00513c90(WORLDINFO_s *world) {
    g_unk009c9cf0.FUN_0064ef90(0, NULL, NULL, world);
}

void FUN_00513cb0(WORLDINFO_s *world) {
    g_unk009c9cf0.FUN_0064f120(world);
}

void FUN_00513cd0(WORLDINFO_s *world) {
    g_unk009c9cf0.FUN_0064f190(world);
}

i32 FUN_00513cf0(WORLDINFO_s *world) {
    if (world->current_level == g_unk009c38cc) {
        GIZMO_s *gizmo = GizmoFindByName(world->gizmoSys2b0c, whipper_gizmotype_id, "Whipper2");
        if (gizmo != NULL && gizmo->object != NULL && (((u8 *)gizmo->object)[0x6f] & 4)) {
            gizmo = GizmoFindByName(world->gizmoSys2b0c, buildit_gizmotype_id, "stack");
            if (gizmo != NULL && gizmo->object != NULL && ((u8 *)gizmo->object)[0x6d] == 0) {
                return 1;
            }
        }
    }
    return 0;
}

static BugPitLevel_0064ed50 g_unk009ca2a0;

void FUN_00513d80(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end) {
    g_unk009ca2a0.FUN_0064ed50(world, buf, end, BUGPITKIND_SPIDER);
}

void FUN_00513db0(WORLDINFO_s *world) {
    g_unk009ca2a0.FUN_0064f2a0(world);
}

void FUN_00513dd0(WORLDINFO_s *world) {
    g_unk009ca2a0.FUN_0064ef90(0, NULL, NULL, world);
}

void FUN_00513df0(WORLDINFO_s *world) {
    g_unk009ca2a0.FUN_0064f120(world);
}

void FUN_00513e10(WORLDINFO_s *world) {
    g_unk009ca2a0.FUN_0064f190(world);
}

void FUN_00513e30(WORLDINFO_s *world) {
    LevGizmo[0] = GizmoFindByName(world->gizmoSys2b0c, plug_gizmotype_id, "Torch_R");
    LevGizmo[1] = GizmoFindByName(world->gizmoSys2b0c, plug_gizmotype_id, "Torch_L");
}

void FUN_00513e90(WORLDINFO_s *world) {
    PLUG_s *plug;
    Unklb1x_5f2_880Set *lights;
    if (LevGizmo[0] != NULL && (plug = (PLUG_s *)LevGizmo[0]->object) != NULL && plug->active) {
        Unk_005d68d0(*(Unklb1x_5f2_880Set **)((u8 *)world + 0x5324), &plug->position.x, 1.0f,
                     FUN_005d6ac0((plug - world->plug_sys->plugs) % 4));
    }
    if (LevGizmo[1] != NULL && (plug = (PLUG_s *)LevGizmo[1]->object) != NULL && plug->active) {
        Unk_005d68d0(*(Unklb1x_5f2_880Set **)((u8 *)world + 0x5324), &plug->position.x, 1.0f,
                     FUN_005d6ac0((plug - world->plug_sys->plugs) % 4));
    }
    Unk_005d68d0(*(Unklb1x_5f2_880Set **)((u8 *)world + 0x5324), &g_unk0091cd60.x, 1.0f, FUN_005d6ac0(1));
    Unk_005d68d0(*(Unklb1x_5f2_880Set **)((u8 *)world + 0x5324), &g_unk0091cd50.x, 1.0f, FUN_005d6ac0(2));
}

// Chooses what the object on the rail hits.
void FUN_00513fd0(RAILCREATURE_s *rail, GameObject_s *obj, f32 range, f32 extra, i32 opponents, i32 *side) {
    obj->force_target = NULL;
    obj->blowup_target = NULL;
    obj->p9b0 = NULL;
    if (obj->b1fc & 0x80) {
        obj->blowup_target = (BlowupTarget_s *)FUN_0050f9a0(obj, obj->facing_angle, &obj->v80, range, 0.0f, rail->spline, side);
    }
    if (obj->blowup_target == NULL) {
        obj->force_target = FUN_0050fd50(obj, range, extra, 1, opponents, 1, side);
        if ((obj->b1fc & 0x80) && obj->force_target == NULL) {
            obj->force_target = FUN_0050fd50(obj, range, extra, 1, opponents, 2, side);
        }
    }
}

void FUN_005140d0(GameObject_s *obj, GameObject_s *target, f32 a, f32 b) {
    nuvec_s *position = NULL;
    i32 damage = 1;
    i32 combo = 0;
    obj->flags9e4 |= 0x40;
    if (g_unk00acc2f4 != 0 && (obj->b1fc & 0x80) && g_unk00933c2c != -1 && obj->b9db == g_unk00933c2c &&
        ((void **)obj->p50->p08)[obj->s9d0] != NULL) {
        ((u8 *)obj)[0x12a3] = ((u8 *)((void **)obj->p50->p08)[obj->s9d0])[0xa];
    }
    if (target != NULL) {
        if ((target->flags1fc & 1) && (target->flags1fc & 0x1000) && target->b257 == 0 &&
            !(obj->collision_max.y < target->collision_min.y || obj->collision_min.y > target->collision_max.y)) {
            if (LEGOCONTEXT_HOLD != -1 && target->b9db == LEGOCONTEXT_HOLD) {
                NewBlockAction((gameobject_s *)target);
                position = &target->v80;
                if (g_unk00acc300 != NULL) {
                    g_unk00acc300(obj, target);
                }
            } else if (!((target->flags1fc & 0x80) && ((g_unk00933c2c != -1 && target->b9db == g_unk00933c2c) ||
                                                       (g_unk00933c1c != -1 && target->b9db == g_unk00933c1c && obj->b9df == 3))) &&
                       FUN_00510480(obj, target, 3.0f)) {
                if (g_unk00acc2f8 != NULL) {
                    damage = g_unk00acc2f8(obj, target);
                }
                if (damage != -1 && Cheats_CheckFlags(0x800)) {
                    damage *= 2;
                }
                if (obj->p54->p24->flags13c & 0x800000) {
                    damage = -1;
                }
                if (!(CInfo[target->b9db].flags & 0x80)) {
                    if (!ObjBlocking(target) && !CannotKill((Obj005dfb50 *)target)) {
                        ObjHitObj(obj, target, damage, ObjHitObj_Flags(obj) | 0x40, 0, 1);
                    } else {
                        NewRumble(obj->p112c->pad, 0.5f, 0);
                        NewRumble(target->p112c->pad, 0.5f, 0);
                        if (!(CInfo[target->b9db].flags & 0x80000000)) {
                            target->facing_angle = NuAtan2D(obj->v80.x - target->v80.x, obj->v80.z - target->v80.z);
                        }
                    }
                    position = &target->v80;
                }
                if (!target->dont_push) {
                    f32 speed = target->p54->p24->run_speed;
                    u16 angle;
                    if (obj->scaled_radius > 1.0f) {
                        speed /= obj->scaled_radius;
                    }
                    angle = obj->facing_angle;
                    if (obj->facing_reversed) {
                        angle += 0x8000;
                    }
                    target->velocity.x += NuSinApprox_0050e380(angle) * speed;
                    target->velocity.z += NuCosApprox_0050e440(angle) * speed;
                }
                if (obj->b9da < 0xff && obj->b9df == 1 && (obj->b1fc & 0x80) && target->b24c == -1 && !(target->f1534 > 0.0f) &&
                    !target->invulnerable &&
                    ((g_unk00acc304 && (obj->p54->p24->flags148 & 0x400)) || (g_unk00acc308 && (obj->p54->p24->flags148 & 0x800)))) {
                    obj->b9da++;
                    combo = 1;
                    if (g_unk00aae224 != NULL && obj->b9da > *g_unk00aae224) {
                        *g_unk00aae224 = obj->b9da;
                    }
                }
            }
        }
    } else {
        GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)obj->blowup_target;
        if (blowup != NULL && !(blowup->flags & 1) && (blowup->flags & 0x4000) && (blowup->flags & 0x800000)) {
            if (!(obj->collision_max.y + obj->scaled_height * 1.5f < blowup->bounds_min.y ||
                  obj->collision_min.y - obj->scaled_height * 1.5f > blowup->bounds_max.y)) {
                position = &blowup->mid_position;
                if (GizmoBlowupBlowup(blowup, 1, 1, 1, obj, 1)) {
                    NewBuzz(obj->p112c->pad, 0.1f, 0);
                }
                NewRumble(obj->p112c->pad, 0.5f, 0);
            }
        }
    }
    if (obj->b9df == 1 && !combo) {
        obj->b9da = 0;
    }
    if (position != NULL) {
        obj->flags1310 |= 0x400;
        if (obj->b1fc & 0x80) {
            GameCam_HitJudder();
        }
    } else {
        obj->flags1310 &= ~0x400;
    }
    if (g_unk00acc2fc != NULL) {
        g_unk00acc2fc(obj, position);
    }
}

// Hitting from a rail creature.
void FUN_005146f0(GameObject_s *obj, i32 pressed, i32 held, f32 delay) {
    i32 sides = (obj->p54->p24->flags148 >> 21) & 1;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    i32 id = Rail_GetRailId(world->rail_sys, obj);
    RAILCREATURE_s *rail = NULL;
    ANIMPACKET_s packet = {0.0f};
    f32 duration;
    if (id != -1) {
        rail = &world->rail_sys->creatures[id];
    }
    duration = 3.0f;
    if (rail == NULL || obj->attack_override == 7) {
        return;
    }
    if (obj->b9db == 0x26) {
        MINIANIMPACKET_s *mini;
        f32 *time;
        if (rail->character_ids[1] != -1) {
            AnimPacket_MiniToFull(&rail->mini_anims[1], &packet);
            mini = &rail->mini_anims[1];
        } else {
            AnimPacket_MiniToFull(&rail->mini_anims[0], &packet);
            mini = &rail->mini_anims[0];
        }
        time = AnimPlaying(&packet, obj->s9d0, 1, 0);
        if (time == NULL) {
            return;
        }
        if (!obj->b9c0 && pressed) {
            if (!(obj->b1fc & 0x80)) {
                obj->b9c0 = qrand() / 0x8000 + 1;
            } else if (!(obj->flags9e4 & 0x40) && !(obj->f98c <= obj->f998)) {
                obj->b9c0 = 1;
            } else {
                obj->b9c0 = 2;
            }
        }
        if (obj->b9df == 1 && obj->b9c0 && (duration = AnimListFrame(CHARACTER_MODEL(rail->character_ids[0]), obj->s9d0, 3)) >= 1.0f &&
            *time >= duration) {
            obj->f98c = 0.0f;
        } else if (obj->b9c0 && obj->f98c <= obj->f998) {
            obj->f98c = 0.0f;
        } else if (obj->b9df == 1) {
            if (!held) {
                obj->f98c = 0.0f;
            }
        } else {
            obj->f98c -= FRAMETIME;
        }
        if (obj->f98c <= 0.0f) {
            obj->b9db = -1;
            if (obj->special_move != -1) {
                if (FUN_0060bc20(obj->special_move, 8)) {
                    if (obj->force_target != NULL) {
                        SetFlicker(obj->force_target, 0.4f);
                        if (obj->force_target->b1fc & 0x80) {
                            TakeHitRumble(obj, 0.7f);
                        }
                    }
                    HitRumble(obj);
                }
            } else if (!(obj->flags9e4 & 0x40)) {
                FUN_005140d0(obj, obj->force_target, 0.0f, 0.0f);
            }
            if (g_unk009b5598 == 0 && obj->b9db == -1) {
                if (obj->flags130c & 0x80000000) {
                    FastWeaponOut(obj, 1);
                }
                if (delay != 0.0f) {
                    obj->f1204 = delay;
                }
            }
            return;
        }
        if (obj->b9df == 1) {
            i32 side = obj->s9d0 == 0x193 ? 2 : obj->s9d0 == 0x194 ? 3 : 0;
            f32 range = AnimDuration(rail->character_ids[0], obj->s9d0, 0.0f,
                                     AnimListFrame(CHARACTER_MODEL(rail->character_ids[0]), obj->s9d0, 0), 0) *
                        NuVecMag(&obj->v13a4) * 0.75f;
            FUN_00513fd0(rail, obj, range, 0.0f, 1, &side);
            if (obj->blowup_target != NULL) {
                FUN_00609ef0((char *)obj, (i32)obj->blowup_target, 0x20);
            }
            FUN_00513fd0(rail, obj, 1.4f, 0.0f, 1, &side);
            if (obj->blowup_target != NULL) {
                FUN_005140d0(obj, obj->force_target, 0.0f, 0.0f);
            }
            return;
        }
        if (!(obj->flags9e4 & 0x40)) {
            duration = AnimListFrame(CHARACTER_MODEL(rail->character_ids[0]), obj->s9d0, 0);
            if (duration > 0.0f && *time >= duration) {
                FUN_005140d0(obj, obj->force_target, 0.0f, 0.0f);
            }
            return;
        }
        if (!pressed) {
            return;
        }
        {
            i32 side;
            i32 animation;
            if (rail->side <= -0.3f || *(u16 *)&obj->anim_packet[0x36] == 0x18e) {
                side = 2;
                animation = 0x191;
            } else if (rail->side >= 0.3f || *(u16 *)&obj->anim_packet[0x36] == 0x18f) {
                side = 3;
                animation = 0x192;
            } else {
                side = 1;
                animation = 0x190;
            }
            duration = AnimDuration(rail->character_ids[0], animation, 0.0f,
                                    AnimListFrame(CHARACTER_MODEL(rail->character_ids[0]), animation, 0), 0) *
                       NuVecMag(&obj->v13a4) * 0.75f;
            FUN_00513fd0(rail, obj, duration, 0.0f, 1, &side);
            if (obj->blowup_target != NULL) {
                FUN_00609ef0((char *)obj, (i32)obj->blowup_target, 0x20);
            }
        }
        duration = AnimDuration(rail->character_ids[0], obj->s9d0, 0.0f, 0.0f, 1);
        obj->flags9e4 &= ~0x40;
        obj->b9db = 0x26;
        obj->f98c = duration;
        obj->f998 = 0.0f;
        obj->b9c0 = 0;
        if (!obj->facing_reversed) {
            obj->f98c += obj->f998;
        }
        mini->flags |= 0x80;
        if (!(obj->p54->p24->flags148 & 0x80)) {
            if (AnimFlags((CHARACTERMODEL_s *)obj->p50, obj->s9d0) & 0x1000000) {
                GameAudio_PlaySfx(0x5d, &obj->v80, 0, 0);
            } else {
                PlaySfx("Swipe", &obj->v80);
            }
        }
        if (obj->p54->p24->flags13c & 0x20) {
            obj->weapon_out = 1;
            SetWeaponOut(obj);
        } else {
            u32 flags = obj->flags130c;
            i32 out = (flags & 0x40000) || obj->weapon_scale_state == 1;
            obj->flags130c = (out << 31) | (flags & 0x7fffffff);
            SetWeaponIn(obj);
        }
        return;
    }
    if (delay != 0.0f && obj->f1204 > 0.0f) {
        obj->f1204 -= FRAMETIME;
        return;
    }
    if (obj->b9db != -1 && !NetCharMatches((NetCharView *)obj, 0x26)) {
        return;
    }
    if (obj->b1fc & 0x80) {
        i32 side;
        i32 animation;
        if (rail->side <= -0.3f || *(u16 *)&obj->anim_packet[0x36] == 0x18e) {
            side = 2;
            animation = 0x191;
        } else if (rail->side >= 0.3f || *(u16 *)&obj->anim_packet[0x36] == 0x18f) {
            side = 3;
            animation = 0x192;
        } else {
            side = 1;
            animation = 0x190;
        }
        duration =
            AnimDuration(rail->character_ids[0], animation, 0.0f, AnimListFrame(CHARACTER_MODEL(rail->character_ids[0]), animation, 0), 0) *
            NuVecMag(&obj->v13a4) * 0.75f;
        FUN_00513fd0(rail, obj, duration, 0.0f, 1, &side);
        if (obj->blowup_target != NULL) {
            FUN_00609ef0((char *)obj, (i32)obj->blowup_target, 0x20);
        }
    }
    if (pressed) {
        i32 side = 0;
        if (!(obj->b1fc & 0x80)) {
            FUN_00513fd0(rail, obj, duration, 0.0f, 1, &side);
        }
        if (obj->force_target == NULL && !(obj->b1fc & 0x80) && obj->attack_override == 0 && obj->use_action != 5) {
            return;
        }
        if (sides) {
            i32 angle;
            if (obj->b1fc & 0x80) {
                angle = obj->p112c->input_magnitude != 0.0f ? obj->p112c->input_angle : 0;
            } else {
                angle = side == 2 ? 0xc000 : side == 3 ? 0x4000 : 0;
            }
            if (id < 0 || id >= world->rail_sys->count) {
                return;
            }
            if ((u16)angle > 0x9555 && (u16)angle < 0xeaaa) {
                if (!(rail->side < -0.01f)) {
                    return;
                }
                obj->s9d0 = 0x191;
            } else if ((u16)angle > 0x1555 && (u16)angle < 0x6aaa) {
                if (!(rail->side > 0.01f)) {
                    return;
                }
                obj->s9d0 = 0x192;
            } else {
                obj->s9d0 = 0x190;
            }
            obj->special_move = -1;
            obj->b9df = 0;
        }
        obj->flags9e4 &= ~1;
        if (obj->b9df != 0xff && ((void **)obj->p50->p0c)[obj->s9d0] != 0) {
            duration = AnimDuration(rail->character_ids[0], obj->s9d0, 0.0f, 0.0f, 1);
            if (duration > 0.0f) {
                obj->flags9e4 &= ~0x40;
                obj->b9db = 0x26;
                obj->f98c = duration;
                obj->f998 = 0.0f;
                obj->b9c0 = 0;
                if (!obj->facing_reversed) {
                    obj->f98c += obj->f998;
                }
                if (!(obj->p54->p24->flags148 & 0x80)) {
                    if (AnimFlags((CHARACTERMODEL_s *)obj->p50, obj->s9d0) & 0x1000000) {
                        GameAudio_PlaySfx(0x5d, &obj->v80, 0, 0);
                    } else {
                        PlaySfx("Swipe", &obj->v80);
                    }
                }
                if (obj->p54->p24->flags13c & 0x20) {
                    obj->weapon_out = 1;
                    SetWeaponOut(obj);
                } else {
                    u32 flags = obj->flags130c;
                    i32 out = (flags & 0x40000) || obj->weapon_scale_state == 1;
                    obj->flags130c = (out << 31) | (flags & 0x7fffffff);
                    SetWeaponIn(obj);
                }
            }
        }
    }
}

void Unk_00515460(void) {
}

void Unk_00515470(void) {
}
