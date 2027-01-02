// legogame/unk_0050af00.cpp: the raft, idol, boulder, bar, truck and disco levels.
#include <new>
#include <stdio.h>
#include <string.h>
#include "legogame/levels_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk0091cb74 = 6800;
f32 g_unk0091cc44 = 2.5f;
f32 g_unk0091cc48 = 0.2f;

struct SOCKPOSITION_s { // size 4
    u8 position;
    i8 sock;     // 0x01
    i16 segment; // 0x02
};

struct SOCK_s { // size 0x184
    u8 pad0[0x184];
};

struct SOCKSYS_s {
    SOCK_s *socks;
};

struct LevelProgressView { // size 0x2e40
    u8 pad0[0x2824];
    u8 flags2824; // 0x2824
    u8 pad2825[0x2e40 - 0x2825];
};

struct GrabberSysView {
    u8 pad0[0x614];
    i32 i614; // 0x614
    u8 pad618[0x660 - 0x618];
    u16 angle_min;       // 0x660
    u16 angle_max;       // 0x662
    u16 start_angle_min; // 0x664
    u16 start_angle_max; // 0x666
    u8 pad668[0x672 - 0x668];
    i8 b672; // 0x672
};

// A truck's passenger place, as gameapi/unk_0063c4b0.cpp keeps it.
struct Unk663db0Entry { // size 0x38
    GIZOBSTACLE_s *key;
    i32 i4;
    GameObject_s *passenger; // 0x08
    u8 padc[0x25 - 0xc];
    u8 b25; // 0x25
    u8 pad26[0x38 - 0x26];
};

struct Unk63c4d0Vec {
    f32 x, y, z;
};

#define LEVEL_ID(LEVEL) (*(i16 *)((u8 *)(LEVEL) + 0x62))
#define IN_AREA(OBJECT, AREA)                                                                                                              \
    ((OBJECT) != NULL && (AREA) != NULL && (AREA)->owner != NULL &&                                                                        \
     ((OBJECT)->area_mask & (1i64 << ((AREA) - ((AIAreaOwner_s *)(AREA)->owner)->areas))) != 0)

extern "C" void ComplexSockPosition(SOCKSYS_s *sock_sys, nuvec_s *position, i32 prior_sock, i32 prior_segment, SOCKPOSITION_s *result);
extern "C" f32 MidDistanceFromSockStart(SOCKSYS_s *system, SOCKPOSITION_s *position);
extern "C" SOCK_s *FindSock(SOCKSYS_s *sys, char *name);
extern "C" void SockOn(SOCKSYS_s *sys, i32 index);
extern "C" void SockOff(SOCKSYS_s *sys, i32 index);
extern "C" void ResetLevel(WORLDINFO_s *world, char *cutscene, i32 unused);
extern "C" void GoToNewLevel(i32 level_index);
extern "C" i32 InStory(void);
extern "C" HINT *Hint_FindHint(i32 id);
void Hint_SetComplete(i32 id);
i32 KillPlayer(GameObject_s *obj, i32 a, i32 force, nuvec_s *pos);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel, f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);
i32 FUN_0048bf00(GameObject_s *obj, i32 kind);
void FUN_0043a0b0(GameObject_s *obj, i32 a, f32 b);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 mode);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *special);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GameAnimSet_SetOffset(GAMEANIMSET_s *set, nuvec_s *offset);
struct UnkAIArea;
i32 CheckPosAIArea(UnkAIArea *area, nuvec_s *position, f32 tolerance);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 a, i32 b, GameObject_s *object);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type, char *name);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);
extern "C" i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 a, i32 b);
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible, i32 b);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
extern "C" GIZAIMESSAGE_s *SetGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, f32 value, GIZAIMESSAGE_s *out);
extern "C" i32 GizBuildIt_AtEnd(void *buildit);
struct GIZBUILDIT_s;
GIZBUILDIT_s *FUN_005cab70(WORLDINFO_s *world, const char *name);
extern "C" void PlaySfx(char *name, nuvec_s *position);
void FUN_0060cd40(f32 *position, f32 radius);
struct Unklb1x_5f2_880Set;
void Unk_005d68d0(Unklb1x_5f2_880Set *set, f32 *pos, f32 r, u32 color);
extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
extern "C" nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
extern "C" void NuMtxPreRotateX(numtx_s *m, i32 a);
extern "C" void NuMtxPreRotateY(numtx_s *m, i32 a);
extern "C" i32 NuRand(struct NURAND *rand);
void FUN_0063c4b0(void);
Unk663db0Entry *FUN_0063c950(void *key);
void Unk_0063c4d0(GIZOBSTACLE_s *key, GIZOBSTACLE_s *other, const char *name, const char *a0, const char *a1, const char *a2,
                  Unk63c4d0Vec *off, i16 w, f32 range, u8 b);

extern Unk663db0Entry lbl_00ad2da8[4];
extern "C" i32 obstacle_gizmotype_id;
extern i32 spinner_gizmotype_id;
extern i32 force_gizmotype_id;
extern i32 g_unk00aae218;
extern "C" i32 MiniCutCam;
extern "C" i32 netclient;
extern "C" f32 LevelConfigFarDistance;
extern f32 g_unk0099d6fc[2];
extern u32 g_unk009bc550;
extern i32 g_unk009369b8;
extern i32 g_unk00933c0c;
extern i16 g_unk00908a78;
extern u8 g_unk009c32e0;
extern LevelProgressView *g_unk009c3d10;
extern GIZBUILDIT_s *g_unk009c3098[12];
extern AREADATA_s *g_unk009c3bac;
extern LEVELDATA_s *g_unk009c386c;
extern LEVELDATA_s *g_unk009c3870;
extern LEVELDATA_s *g_unk009c3874;
extern LEVELDATA_s *g_unk009c3878;
extern LEVELDATA_s *g_unk009c387c;
extern LEVELDATA_s *g_unk009c3894;

// The raft.
static AILOCATOR_s *g_unk009c8c4c;
static GameObject_s *g_unk009c8c50;
static nuvec_s g_unk009c9bcc;
// The boulder's place on the camera path, and whether it has caught a player.
static SOCKPOSITION_s g_unk009c879c;
i32 g_unk009c8cf4;
// The crane's angles.
static u16 g_unk009c8cc0;
static u16 g_unk009c8770;
// The flying wing's camera paths.
static i32 g_unk009c8c18;
static i32 g_unk009c8768;
static i32 g_unk009c8cec;
static i32 g_unk009c87e4;
// The trucks.
static GIZOBSTACLE_s *g_unk009c8c1c[4];
static GIZOBSTACLE_s *g_unk009c8c2c[4];
static GIZOBSTACLE_s *g_unk009c8c3c[4];
static GIZOBSTACLE_s *g_unk009c8764;
static GIZAIMESSAGE_s *g_unk009c8cc4[4];
static Unk63c4d0Vec g_unk009c8cb4;
static i32 g_unk009c8be8[4];
i32 g_unk009c8750;
i32 g_unk009c8cb0;
// The fan's angle.
static u16 g_unk009c8c54;
// The forklifts, and the player driving one.
static AILOCATOR_s *g_unk009c87d4;
static GameObject_s *g_unk009c87d8;
static GameObject_s *g_unk009c87dc;
static GameObject_s *g_unk009c87e0;
static nuvec_s g_unk009c9bdc;

static void VuVecSet_0050af00(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0050af00(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0050af00(v, x, y, z, w);
}

void FUN_0050af30(WORLDINFO_s *world) {
    g_unk009c8c4c = AIPathFindLocator(world->aiSys2bf8, "raft");
    g_unk009c8c50 = GetNamedGameObject(world->aiSys2bf8, "ai_raft");
}

// The raft's locator follows the raft.
void FUN_0050af80(WORLDINFO_s *world) {
    if (g_unk009c8c4c != NULL && g_unk009c8c50 != NULL && (g_unk009c8c50->flags1fc & 0x1000)) {
        nuvec_s offset;
        g_unk009c8c4c->position = *(nuvec_s *)((u8 *)g_unk009c8c50 + 0xbf0);
        NuVecRotateY(&offset, &g_unk009c9bcc, g_unk009c8c50->u246);
        NuVecAdd(&g_unk009c8c4c->position, &g_unk009c8c4c->position, &offset);
        g_unk009c8c4c->path_info = *(AIPATHINFO *)&g_unk009c8c50->path;
        if (!(((u8 *)g_unk009c8c50)[0x3f6] & 1)) {
            GameObject_s *raft = g_unk009c8c50;
            raft->flags1414 |= 8;
            if (raft->p1158 != NULL) {
                GameObject_s **linked = &raft->p1158;
                (*linked)->flags1414 |= 8;
            }
        }
    }
}

void FUN_0050b080(WORLDINFO_s *world) {
    NuSpecialFind(world->scn140, &LevHSpecial[0], "idoltemp", 1);
    LevGizObst[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle103");
}

void FUN_0050b0d0(WORLDINFO_s *world) {
    if (LevGizObst[0] != NULL && NuSpecialExistsFn(&LevHSpecial[0]) && !NuSpecialGetVisibilityFn(&LevHSpecial[0])) {
        GAMEANIMSET_s *set = LevGizObst[0]->parts;
        if (set != NULL && set->state != 2) {
            set->state = 2;
        }
    }
}

void FUN_0050b130(WORLDINFO_s *world) {
    LevGizObst[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "obstacle1");
    g_unk009c879c.sock = -1;
    g_unk009c879c.segment = -1;
    g_unk009c8cf4 = 0;
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "Attempts", NULL);
}

// The boulder rolls along the camera path; a player it reaches or passes
// loses the attempt, and after three the level moves on.
void FUN_0050b1a0(WORLDINFO_s *world) {
    i32 caught = 0;
    i32 i;
    if (LevGizObst[0] != NULL && (((u8 *)LevGizObst[0]->parts)[0xa] & 1)) {
        ComplexSockPosition(world->sock_sys, &LevGizObst[0]->v28, g_unk009c879c.sock, g_unk009c879c.segment, &g_unk009c879c);
        f32 distance = MidDistanceFromSockStart(world->sock_sys, &g_unk009c879c);
        for (i = 0; i < 2; i++) {
            if (Player[i] != NULL) {
                f32 distance_squared = NuVecDistSqr(&Player[i]->v80, &LevGizObst[0]->v28, NULL);
                if (distance_squared < LevGizObst[0]->f6c * LevGizObst[0]->f6c) {
                    caught = 1;
                } else if (Player[i]->sock_id == g_unk009c879c.sock &&
                           MidDistanceFromSockStart(world->sock_sys, (SOCKPOSITION_s *)&Player[i]->sock_pos870) < distance) {
                    caught = 1;
                    break;
                }
            }
        }
        if (caught) {
            if (LevAIMessage[0] != NULL) {
                LevAIMessage[0]->value += 1.0;
                if (LevAIMessage[0]->value < 3.0f) {
                    ResetLevel(NULL, NULL, 1);
                    return;
                }
            }
            if (!FreePlay && g_unk009c387c != NULL) {
                g_unk009c8cf4 = 1;
                GoToNewLevel(LEVEL_ID(g_unk009c387c));
            } else {
                GoToNewLevel(LEVEL_ID(g_unk009c3878));
            }
        }
    }
}

i32 FUN_0050b380(WORLDINFO_s *world) {
    if (world->area != NULL && world->area == g_unk009c3bac) {
        if (InStory()) {
            if (g_unk009c386c != NULL) {
                i8 index = ((i8 *)g_unk009c386c)[0xd8];
                if (index != -1 && (g_unk009c3d10[index].flags2824 & 1)) {
                    return 1;
                }
            }
        } else if (world->current_level == g_unk009c3870 || world->current_level == g_unk009c3874 ||
                   (world->current_level == g_unk009c386c && NuSpecialExistsFn(&LevHSpecial[0]) &&
                    !NuSpecialGetVisibilityFn(&LevHSpecial[0]))) {
            return 1;
        }
    }
    return 0;
}

void FUN_0050b450(WORLDINFO_s *world) {
    LevArea[0] = AISysFindArea(world->aiSys2bf8, "BAR");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "BarOnFire", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "BeenToBalcony", NULL);
    LevAIMessage[2] = CheckGizAIMessage(gizaimessagesys, "FightPhase", NULL);
    LevGizObst[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "UPPER_ACCESS");
}

// A player who stands in the bar while it burns loses coins and dies.
void FUN_0050b4f0(WORLDINFO_s *world) {
    if (g_unk009c32e0 == 0 && LevAIMessage[2] != NULL && LevAIMessage[2]->value > 0.0f) {
        g_unk009bc550 |= 4;
        g_unk009c32e0 = 1;
    }
    if (LevArea[0] != NULL && LevArea[0]->owner != NULL && LevAIMessage[0] != NULL && LevAIMessage[0]->value > 0.0f) {
        for (i32 i = 0; i < g_unk00aae218; i++) {
            GameObject_s *object = Player[i];
            if (object != NULL && (object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->b257 == 0 && (object->flags1fc & 0x80) &&
                (object->area_mask & (1i64 << (LevArea[0] - ((AIAreaOwner_s *)LevArea[0]->owner)->areas))) != 0) {
                i32 coins = FUN_0048bf00(object, 1);
                if (coins > 0) {
                    AddPickups(coins, 0, 0, 0, &object->v80, NULL, 2.0f, object->b24c, 1.0f, LevelConfigFarDistance, NULL, 1, 0);
                }
                FUN_0043a0b0(object, 1, 0.0f);
                KillPlayer(object, 3, 1, NULL);
            }
        }
    }
    if (!(g_unk009bc550 & 2) && LevGizObst[0] != NULL) {
        if (LevGizObst[0]->parts->state == 0) {
            HINT *hint = Hint_FindHint(0x395);
            if (hint != NULL) {
                ((u8 *)hint)[0x16] = 0;
            }
        } else {
            g_unk009bc550 |= 2;
            Hint_SetComplete(g_unk009369b8);
        }
    }
}

i32 FUN_0050b710(WORLDINFO_s *world) {
    if (world->current_level == g_unk009c3894) {
        GIZAIMESSAGE_s *defeated = CheckGizAIMessage(gizaimessagesys, "DefeatedSnake", NULL);
        GIZAIMESSAGE_s *spawned = CheckGizAIMessage(gizaimessagesys, "SPAWN_BOSS", NULL);
        if (spawned->value != 0.0f && defeated->value == 0.0f) {
            return 1;
        }
    }
    return 0;
}

static BugPitLevel_0064ed50 g_unk009c92b0;

void FUN_0050b790(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end) {
    g_unk009c92b0.FUN_0064ed50(world, buf, end, BUGPITKIND_SNAKE);
}

void FUN_0050b7c0(WORLDINFO_s *world) {
    g_unk009c92b0.FUN_0064f2a0(world);
}

void FUN_0050b7e0(WORLDINFO_s *world) {
    LevGizObst[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "Fire");
    LevGizObst[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "TorchFall2");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "FireTriggered", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "StatueFallen", NULL);
    LevAIMessage[2] = CheckGizAIMessage(gizaimessagesys, "FoundArk", NULL);
}

void FUN_0050b880(WORLDINFO_s *world) {
    if (LevAIMessage[0] != NULL && LevAIMessage[2] != NULL && LevAIMessage[0]->value == 1.0f && LevAIMessage[2]->value == 0.0f) {
        FUN_0060cd40(&LevGizObst[0]->position.x, 2.0f);
        Unk_005d68d0(*(Unklb1x_5f2_880Set **)((u8 *)world + 0x5324), &LevGizObst[0]->position.x, 2.0f, 0xff2dffff);
    }
    if (LevAIMessage[0] != NULL && LevAIMessage[2] != NULL && LevAIMessage[1]->value == 1.0f && LevAIMessage[2]->value == 1.0f) {
        FUN_0060cd40(&LevGizObst[1]->position.x, 1.5f);
    }
    g_unk009c92b0.FUN_0064ef90(0, NULL, NULL, world);
}

void Unk_0050b9b0(void) {
}

void FUN_0050b9c0(WORLDINFO_s *world) {
    g_unk009c92b0.FUN_0064f120(world);
}

void Unk_0050b9e0(void) {
}

void FUN_0050b9f0(WORLDINFO_s *world) {
    g_unk009c92b0.FUN_0064f190(world);
}

void FUN_0050ba10(WORLDINFO_s *world) {
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "FoundArk", NULL);
}

void FUN_0050ba40(WORLDINFO_s *world) {
    if (LevAIMessage[0] != NULL) {
        LevAIMessage[0]->value = 1.0f;
    }
}

static BugPitLevel_0064ed50 g_unk009c8d00;

void FUN_0050ba60(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end) {
    g_unk009c8d00.FUN_0064ed50(world, buf, end, BUGPITKIND_SNAKE);
}

void FUN_0050ba90(WORLDINFO_s *world) {
    g_unk009c8d00.FUN_0064f2a0(world);
}

void FUN_0050bab0(WORLDINFO_s *world) {
    g_unk009c8d00.FUN_0064ef90(0, NULL, NULL, world);
}

void FUN_0050bad0(WORLDINFO_s *world) {
    g_unk009c8d00.FUN_0064f120(world);
}

void FUN_0050baf0(WORLDINFO_s *world) {
    g_unk009c8d00.FUN_0064f190(world);
}

void FUN_0050bb10(WORLDINFO_s *world) {
    g_unk009c8770 = g_unk009c8cc0 = 0;
}

#define CAN_WORK_CRANE(PLAYER) ((PLAYER) != NULL && (*(u32 *)(*(u8 **)((u8 *)(PLAYER)->p54 + 0x24) + 0xfc) & 0x80000))

void FUN_0050bb30(WORLDINFO_s *world) {
    GameObject_s *driver = NULL;
    if (world != NULL && world->grabber_sys != NULL && ((GrabberSysView *)world->grabber_sys)->b672 != 0) {
        if (g_unk009c8cc0 == 0 && g_unk009c8770 == 0) {
            ((GrabberSysView *)world->grabber_sys)->angle_min = ((GrabberSysView *)world->grabber_sys)->start_angle_min;
            ((GrabberSysView *)world->grabber_sys)->angle_max = ((GrabberSysView *)world->grabber_sys)->start_angle_max;
            g_unk009c8cc0 = ((GrabberSysView *)world->grabber_sys)->angle_min;
            g_unk009c8770 = ((GrabberSysView *)world->grabber_sys)->angle_max;
            return;
        }
        if (CAN_WORK_CRANE(player)) {
            driver = player;
        } else if (CAN_WORK_CRANE(player2)) {
            driver = player2;
        }
        if (((GrabberSysView *)world->grabber_sys)->i614 == 0 && (driver == NULL || driver->u246 <= g_unk009c8770 - g_unk0091cb74)) {
            ((GrabberSysView *)world->grabber_sys)->angle_max = g_unk009c8770 - g_unk0091cb74;
        } else {
            ((GrabberSysView *)world->grabber_sys)->angle_max = g_unk009c8770;
        }
    }
    if (!(Player[1]->b1fc & 0x80) && Player[1]->p1158 != NULL) {
        ReleaseTakeOver(Player[1], 1);
    }
    if (!(Player[0]->b1fc & 0x80) && Player[0]->p1158 != NULL) {
        ReleaseTakeOver(Player[0], 1);
    }
}

void FUN_0050bcc0(WORLDINFO_s *world) {
    SOCK_s *sock;
    sock = FindSock(world->sock_sys, "main_cam1");
    g_unk009c8c18 = sock - world->sock_sys->socks;
    sock = FindSock(world->sock_sys, "main_cam2");
    g_unk009c8768 = sock - world->sock_sys->socks;
    sock = FindSock(world->sock_sys, "main_cam3");
    g_unk009c8cec = sock - world->sock_sys->socks;
    sock = FindSock(world->sock_sys, "flying_cam1");
    g_unk009c87e4 = sock - world->sock_sys->socks;
}

void FUN_0050bdb0(WORLDINFO_s *world) {
    FUN_0063c4b0();
    g_unk009c8c1c[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK1_DRIVER");
    g_unk009c8c1c[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK2_DRIVER");
    g_unk009c8cc4[0] = CheckGizAIMessage(gizaimessagesys, "truck_phase1", NULL);
    g_unk009c8cb4.x = 0.028f;
    g_unk009c8cb4.y = 0.32f;
    g_unk009c8cb4.z = 0.0f;
    Unk_0063c4d0(g_unk009c8c1c[0], NULL, "truck1_drivernull", "Truck_Idle", "Truck_GetIn", "Truck_GetOut", &g_unk009c8cb4, -0x4000, 0.36f,
                 1);
    Unk_0063c4d0(g_unk009c8c1c[1], NULL, "truck2_drivernull", "Truck_Idle", "Truck_GetIn", "Truck_GetOut", &g_unk009c8cb4, -0x4000, 0.36f,
                 1);
}

#define OBSTACLE_OUTPUT(WORLD, OBSTACLE)                                                                                                   \
    GizmoGetOutput((WORLD)->gizmoSys2b0c, GizmoFindByData((WORLD)->gizmoSys2b0c, obstacle_gizmotype_id, OBSTACLE), 0, 1)

// While a player flies the wing its own camera path is on; on foot, the main
// three are.
void FUN_0050bee0(WORLDINFO_s *world) {
    if ((Player[0] != NULL && Player[0]->type15b0 == g_unk00908a78 && (Player[0]->b1fc & 0x80)) ||
        (Player[1] != NULL && Player[1]->type15b0 == g_unk00908a78 && (Player[1]->b1fc & 0x80))) {
        if (Player[0] != NULL && Player[0]->type15b0 == g_unk00908a78) {
            Player[0]->flags1410 |= 0x1000000;
        }
        if (Player[1] != NULL && Player[1]->type15b0 == g_unk00908a78) {
            Player[1]->flags1410 |= 0x1000000;
        }
        SockOn(world->sock_sys, g_unk009c87e4);
        SockOff(world->sock_sys, g_unk009c8c18);
        SockOff(world->sock_sys, g_unk009c8768);
        SockOff(world->sock_sys, g_unk009c8cec);
    } else {
        if (Player[0] != NULL) {
            Player[0]->flags1410 &= ~0x1000000;
        }
        if (Player[1] != NULL) {
            Player[1]->flags1410 &= ~0x1000000;
        }
        SockOff(world->sock_sys, g_unk009c87e4);
        SockOn(world->sock_sys, g_unk009c8c18);
        SockOn(world->sock_sys, g_unk009c8768);
        SockOn(world->sock_sys, g_unk009c8cec);
    }
    if (MiniCutCam) {
        GameObject_s *wing = GetNamedGameObject(world->aiSys2bf8, "flyingwing");
        if (wing != NULL) {
            wing->u246 = wing->yaw58 = wing->facing_angle = SeekRot(wing->u246, 0, 10.0f);
        }
        if (Player[1] != NULL && Player[1]->type15b0 == g_unk00908a78) {
            ReleaseTakeOver(Player[1], 1);
        }
        if (Player[0] != NULL && Player[0]->type15b0 == g_unk00908a78) {
            ReleaseTakeOver(Player[0], 1);
        }
    }
    if (Player[1] != NULL && Player[1]->type15b0 == g_unk00908a78 && !(Player[1]->b1fc & 0x80)) {
        ReleaseTakeOver(Player[1], 1);
    }
    if (Player[0] != NULL && Player[0]->type15b0 == g_unk00908a78 && !(Player[0]->b1fc & 0x80)) {
        ReleaseTakeOver(Player[0], 1);
    }
    if (OBSTACLE_OUTPUT(world, g_unk009c8c1c[0]) && lbl_00ad2da8[0].passenger != NULL) {
        lbl_00ad2da8[0].passenger->b9d9 = 3;
    }
    if (OBSTACLE_OUTPUT(world, g_unk009c8c1c[1]) && lbl_00ad2da8[1].passenger != NULL) {
        lbl_00ad2da8[1].passenger->b9d9 = 3;
    }
}

void FUN_0050c270(void) {
    g_unk009c8750 = -1;
    g_unk009c8cb0 = -1;
}

void FUN_0050c290(WORLDINFO_s *world) {
    nuhspecial_s truck;
    nuhspecial_s jumper;
    FUN_0063c4b0();
    g_unk009c8c1c[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK2_DRIVE");
    g_unk009c8c1c[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK7_DRIVE");
    g_unk009c8c1c[2] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK9_DRIVE");
    g_unk009c8c1c[3] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK14_DRIVE");
    g_unk009c8c2c[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK2_ENDLOOP");
    g_unk009c8c2c[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK7_ENDLOOP");
    g_unk009c8c2c[2] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK9_ENDLOOP");
    g_unk009c8c2c[3] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK14_ENDLOOP");
    g_unk009c8c3c[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK2_WILDLOOP");
    g_unk009c8c3c[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK7_WILDLOOP");
    g_unk009c8c3c[2] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK9_WILDLOOP");
    g_unk009c8c3c[3] = GizObstacle_FindByName(world->giz_obstacle_sys, "TRUCK14_WILDLOO");
    NuSpecialFind(world->scn140, &truck, "MK_TRUCK", 1);
    g_unk009c8750 = FindPlatInst(NuSpecialGetInstanceix(&truck));
    NuSpecialFind(world->scn140, &jumper, "killthejumper", 1);
    g_unk009c8cb0 = FindPlatInst(NuSpecialGetInstanceix(&jumper));
    memset(g_unk009c8be8, 0, sizeof(g_unk009c8be8));
    g_unk009c8764 = GizObstacle_FindByName(world->giz_obstacle_sys, "DRIVEWHEELS");
    g_unk009c8cc4[0] = CheckGizAIMessage(gizaimessagesys, "truck_phase1", NULL);
    g_unk009c8cc4[1] = CheckGizAIMessage(gizaimessagesys, "truck_phase2", NULL);
    g_unk009c8cc4[2] = CheckGizAIMessage(gizaimessagesys, "truck_phase3", NULL);
    g_unk009c8cc4[3] = CheckGizAIMessage(gizaimessagesys, "truck_phase4", NULL);
    g_unk009c8cb4.x = 0.028f;
    g_unk009c8cb4.y = 0.32f;
    g_unk009c8cb4.z = 0.0f;
    i32 b = 1;
    for (i32 i = 0; i < 4; i++) {
        if (FUN_0063c950(g_unk009c8c1c[i]) == NULL) {
            if (i > 2) {
                b = 0;
            }
            Unk_0063c4d0(g_unk009c8c1c[i], g_unk009c8c3c[i], "", "Truck_Idle", "Truck_GetIn", "Truck_GetOut", &g_unk009c8cb4, 0x4000, 1.0f,
                         b);
        }
    }
    g_unk0099d6fc[0] = -3.0f;
    g_unk0099d6fc[1] = 0.8f;
}

void FUN_0050c5f0(WORLDINFO_s *world) {
    i32 i;
    GameObject_s *object = GetNamedGameObject(world->aiSys2bf8, "Colonel_Dietrich");
    if (object != NULL) {
        object->u246 = 0x4000;
    }
    object = GetNamedGameObject(world->aiSys2bf8, "MajorToht");
    if (object != NULL) {
        object->u246 = 0x4000;
    }
    object = GetNamedGameObject(world->aiSys2bf8, "belloq_desert");
    if (object != NULL) {
        object->u246 = 0x4000;
    }
    for (i = 0; i < 2; i++) {
        if (Player[i] != NULL) {
            Player[i]->flags1414 |= 8;
            if (Player[i]->b257 == 0 && !(Player[i]->f1544 > 0.0f)) {
                if (Player[i]->b1fc & 0x80) {
                    if (Player[i]->b9db == g_unk00933c0c && Player[i]->techno != NULL &&
                        NuSpecialExistsFn((nuhspecial_s *)((u8 *)Player[i]->techno + 0x2c))) {
                        Player[i]->safe_platform_id =
                            FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)((u8 *)Player[i]->techno + 0x2c)));
                    } else if (Player[i]->b24d != 0 && Player[i]->supporting_platform_id != -1 && g_unk009c8750 != 0 &&
                               Player[i]->supporting_platform_id != g_unk009c8750 && g_unk009c8cb0 != 0 &&
                               Player[i]->supporting_platform_id != g_unk009c8cb0) {
                        Player[i]->safe_platform_id = Player[i]->supporting_platform_id;
                    }
                } else {
                    Player[i]->safe_platform_id = Player[i == 0]->safe_platform_id;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (g_unk009c8cc4[i]->value == 1.0f) {
            if (lbl_00ad2da8[i].passenger != NULL) {
                lbl_00ad2da8[i].passenger->b9d9 = 3;
            }
        } else if (g_unk009c8cc4[i]->value == 2.0f) {
            lbl_00ad2da8[i].b25 = 1;
        } else if (g_unk009c8cc4[i]->value == 3.0f) {
            if (!OBSTACLE_OUTPUT(world, g_unk009c8c2c[i])) {
                GizObstacle_PlayForwards(g_unk009c8c2c[i]);
            }
        } else {
            lbl_00ad2da8[i].b25 = 0;
        }
    }
    i32 shown = 0;
    for (i = 0; i < 4; i++) {
        if (!MiniCutCam && lbl_00ad2da8[i].key != NULL && (lbl_00ad2da8[i].key->flags & 1) && (lbl_00ad2da8[i].key->flags & 2) &&
            ((lbl_00ad2da8[i].key->parts->flags_low & 1) ||
             (lbl_00ad2da8[i].passenger != NULL && (lbl_00ad2da8[i].passenger->b1fc & 0x80) && lbl_00ad2da8[i].passenger->b9d9 == 2 &&
              OBSTACLE_OUTPUT(world, g_unk009c8c3c[i])))) {
            g_unk009c8be8[i] = 1;
        } else if (MiniCutCam || !OBSTACLE_OUTPUT(world, g_unk009c8c3c[i])) {
            g_unk009c8be8[i] = 0;
        }
        if (g_unk009c8be8[i] != 0 && lbl_00ad2da8[i].key != NULL) {
            nuvec_s offset;
            nuvec_s *position = NuSpecialGetDrawPos(&lbl_00ad2da8[i].key->parts->objects->special);
            NuVecSub(&offset, position, NuSpecialGetPos(&g_unk009c8764->parts->objects->special));
            GameAnimSet_SetOffset(g_unk009c8764->parts, &offset);
            GizObstacle_PlayForwards(g_unk009c8764);
            GizmoSetVisibility(world->gizmoSys2b0c, GizmoFindByData(world->gizmoSys2b0c, obstacle_gizmotype_id, g_unk009c8764), 1, 1);
            shown = 1;
        }
    }
    if (!shown) {
        GizmoSetVisibility(world->gizmoSys2b0c, GizmoFindByData(world->gizmoSys2b0c, obstacle_gizmotype_id, g_unk009c8764), 0, 1);
        g_unk009c8764->flags &= ~2;
    }
}

void Unk_0050cb00(void) {
}

void FUN_0050cb10(WORLDINFO_s *world) {
    LevGizmo[0] = GizmoFindByName(world->gizmoSys2b0c, spinner_gizmotype_id, "spinner2");
    NuSpecialFind(world->scn140, &LevHSpecial[0], "fan3", 0);
    NuSpecialFind(world->scn140, &LevHSpecial[1], "dummy_fan", 0);
    if (NuSpecialExistsFn(&LevHSpecial[0])) {
        NuSpecialSetVisibility(&LevHSpecial[0], 0);
        g_unk009c8c54 = 0;
    }
}

void FUN_0050cbb0(WORLDINFO_s *world) {
    g_unk009c8c54 += FRAMETIME * 3.0 * 65536.0;
}

void FUN_0050cc20(WORLDINFO_s *world) {
    if (LevGizmo[0] != NULL && LevGizmo[0]->object != NULL && NuSpecialExistsFn(&LevHSpecial[0]) && NuSpecialExistsFn(&LevHSpecial[1])) {
        u8 *spinner = (u8 *)LevGizmo[0]->object;
        numtx_s matrix = *NuSpecialGetMtx(&LevHSpecial[0]);
        NuMtxPreRotateY(&matrix, *(u16 *)(spinner + 0x7c));
        NuMtxPreRotateX(&matrix, g_unk009c8c54);
        NuSpecialDrawAt(&LevHSpecial[0], &matrix);
    }
}

void FUN_0050cce0(WORLDINFO_s *world) {
    g_unk009c87d4 = AIPathFindLocator(world->aiSys2bf8, "forklift");
    g_unk009c87d8 = GetNamedGameObject(world->aiSys2bf8, "forkLift_1");
    g_unk009c87dc = GetNamedGameObject(world->aiSys2bf8, "forkLift_2");
}

// The locator follows the forklift the only player drives.
void FUN_0050cd40(WORLDINFO_s *world) {
    nuvec_s offset;
    i32 count = 0;
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] != NULL && (Player[i]->flags1fc & 0x1000) && Player[i]->b257 == 0 && (Player[i]->flags1fc & 0x80)) {
            count++;
            if (count >= 2) {
                return;
            }
            g_unk009c87e0 = Player[i];
        }
    }
    if (g_unk009c87d4 != NULL && g_unk009c87d8 != NULL && g_unk009c87e0 != NULL) {
        if (g_unk009c87e0->p1158 != NULL && g_unk009c87e0 == g_unk009c87d8) {
            g_unk009c87d4->position = *(nuvec_s *)((u8 *)g_unk009c87d8 + 0xbf0);
            NuVecRotateY(&offset, &g_unk009c9bdc, g_unk009c87d8->u246);
            NuVecAdd(&g_unk009c87d4->position, &g_unk009c87d4->position, &offset);
            g_unk009c87d4->path_info = *(AIPATHINFO *)&g_unk009c87d8->path;
        } else if (g_unk009c87e0->p1158 != NULL && g_unk009c87e0 == g_unk009c87dc) {
            g_unk009c87d4->position = *(nuvec_s *)((u8 *)g_unk009c87dc + 0xbf0);
            NuVecRotateY(&offset, &g_unk009c9bdc, g_unk009c87dc->u246);
            NuVecAdd(&g_unk009c87d4->position, &g_unk009c87d4->position, &offset);
            g_unk009c87d4->path_info = *(AIPATHINFO *)&g_unk009c87dc->path;
        }
    }
}

void FUN_0050cef0(WORLDINFO_s *world) {
    LevArea[0] = AISysFindArea(world->aiSys2bf8, "PuzzArea");
    LevBlowUp[0] = GizmoBlowUp_FindByName(world, "woodenbucket7");
}

// The bucket breaks when it leaves the puzzle's area.
void FUN_0050cf30(WORLDINFO_s *world) {
    if (LevArea[0] != NULL && LevBlowUp[0] != NULL && (*(u32 *)((u8 *)LevBlowUp[0] + 0xa0) & 0x800000) &&
        !CheckPosAIArea((struct UnkAIArea *)LevArea[0], &LevBlowUp[0]->mid_position, *(f32 *)((u8 *)LevBlowUp[0] + 0xb4))) {
        *(f32 *)((u8 *)LevBlowUp[0] + 0xdc) = 1.0f;
        GizmoBlowupBlowup(LevBlowUp[0], 0, -1, 0, NULL, 0);
        GizmoBlowupAddDefaultExplosionDebris(&LevBlowUp[0]->mid_position);
        GizmoBlowUp_AddEffects(&LevBlowUp[0]->mid_position, LevBlowUp[0], 1, 3, NULL);
    }
}

// The disco floor: the players light its panels in pairs.
struct DiscoFloor {              // size 0x3e8
    AIAREA_s *area;              // 0x000
    nuhspecial_s dot_off[16];    // 0x004
    nuhspecial_s dot_flash[16];  // 0x0c4
    nuhspecial_s dot_select[16]; // 0x184
    nuhspecial_s dot_finish[16]; // 0x244
    nuhspecial_s dot_on[16];     // 0x304
    char tile[16];               // 0x3c4
    char count;                  // 0x3d4
    char state;                  // 0x3d5
    char select[2];              // 0x3d6
    f32 timer;                   // 0x3d8
    char lit;                    // 0x3dc
    GIZAIMESSAGE_s *message_3e0; // 0x3e0
    GIZAIMESSAGE_s *message_3e4; // 0x3e4
};

static DiscoFloor g_unk009c87e8;
static nuhspecial_s g_unk009c8bd0;
static nuhspecial_s g_unk009c8bdc;
static nuhspecial_s g_unk009c8bf8;
static nuhspecial_s g_unk009c8c04;
static nuhspecial_s g_unk009c8c88;
static nuhspecial_s g_unk009c8c94;
static nuhspecial_s g_unk009c8774;
static nuhspecial_s g_unk009c8780;
static nuhspecial_s g_unk009c8cd4;
static nuhspecial_s g_unk009c8c7c;
static nuhspecial_s g_unk009c8c58[3];
static GIZMO_s *g_unk009c8ce0[3];
static i32 g_unk009c876c;
// The panels in each state, a bit for each.
static i16 g_unk009c8754;
static i16 g_unk009c8756;
static i16 g_unk009c8758;
static i16 g_unk009c875a;
static i16 g_unk009c875c;
static i16 g_unk009c875e;
char g_unk009c8760;

i32 FUN_0050cfe0() {
    return g_unk009c8760 != 0;
}

void FUN_0050cff0(WORLDINFO_s *world) {
    char name[32];
    i32 i;
    memset(&g_unk009c87e8, 0, sizeof(g_unk009c87e8));
    g_unk009c87e8.count = 0;
    do {
        if (g_unk009c87e8.count < 9) {
            sprintf(name, "dot_off_0%d", g_unk009c87e8.count + 1);
        } else {
            sprintf(name, "dot_off_%d", g_unk009c87e8.count + 1);
        }
        NuSpecialFind(world->scn140, &g_unk009c87e8.dot_off[g_unk009c87e8.count], name, 1);
        if (g_unk009c87e8.count < 9) {
            sprintf(name, "dot_flash_0%d", g_unk009c87e8.count + 1);
        } else {
            sprintf(name, "dot_flash_%d", g_unk009c87e8.count + 1);
        }
        NuSpecialFind(world->scn140, &g_unk009c87e8.dot_flash[g_unk009c87e8.count], name, 1);
        if (g_unk009c87e8.count < 9) {
            sprintf(name, "dot_select_0%d", g_unk009c87e8.count + 1);
        } else {
            sprintf(name, "dot_select_%d", g_unk009c87e8.count + 1);
        }
        NuSpecialFind(world->scn140, &g_unk009c87e8.dot_select[g_unk009c87e8.count], name, 1);
        if (g_unk009c87e8.count < 9) {
            sprintf(name, "dot_finish_0%d", g_unk009c87e8.count + 1);
        } else {
            sprintf(name, "dot_finish_%d", g_unk009c87e8.count + 1);
        }
        NuSpecialFind(world->scn140, &g_unk009c87e8.dot_finish[g_unk009c87e8.count], name, 1);
        if (g_unk009c87e8.count < 9) {
            sprintf(name, "dot_on_0%d", g_unk009c87e8.count + 1);
        } else {
            sprintf(name, "dot_on_%d", g_unk009c87e8.count + 1);
        }
        NuSpecialFind(world->scn140, &g_unk009c87e8.dot_on[g_unk009c87e8.count], name, 1);
        if (!NuSpecialExistsFn(&g_unk009c87e8.dot_off[g_unk009c87e8.count]) ||
            !NuSpecialExistsFn(&g_unk009c87e8.dot_flash[g_unk009c87e8.count]) ||
            !NuSpecialExistsFn(&g_unk009c87e8.dot_select[g_unk009c87e8.count]) ||
            !NuSpecialExistsFn(&g_unk009c87e8.dot_finish[g_unk009c87e8.count])) {
            break;
        }
        g_unk009c87e8.count++;
    } while (g_unk009c87e8.count < 16);
    g_unk009c87e8.area = AISysFindArea(world->aiSys2bf8, "DISCO");
    NuSpecialFind(world->scn140, &g_unk009c8bd0, "walllights1", 1);
    NuSpecialFind(world->scn140, &g_unk009c8bdc, "walllights2", 1);
    NuSpecialFind(world->scn140, &g_unk009c8bf8, "walllights1_disco", 1);
    NuSpecialFind(world->scn140, &g_unk009c8c04, "walllights2_disco", 1);
    NuSpecialFind(world->scn140, &g_unk009c8c88, "striplights1", 1);
    NuSpecialFind(world->scn140, &g_unk009c8c94, "striplights1b", 1);
    NuSpecialFind(world->scn140, &g_unk009c8774, "discolight1", 1);
    NuSpecialFind(world->scn140, &g_unk009c8780, "discolight2", 1);
    NuSpecialFind(world->scn140, &g_unk009c8cd4, "discorm_wall_on", 1);
    NuSpecialFind(world->scn140, &g_unk009c8c7c, "discorm_wall_off", 1);
    g_unk009c3098[0] = FUN_005cab70(world, "SpeakerBuild1A");
    g_unk009c3098[1] = FUN_005cab70(world, "SpeakerBuild1B");
    g_unk009c3098[2] = FUN_005cab70(world, "SpeakerBuild2A");
    g_unk009c3098[3] = FUN_005cab70(world, "SpeakerBuild2B");
    for (i = 0; i < 3; i++) {
        sprintf(name, "disco_on_spin%d", i + 3);
        NuSpecialFind(world->scn140, &g_unk009c8c58[i], name, 1);
        if (netclient == 0) {
            sprintf(name, "disco_off%d", i + 1);
            g_unk009c8ce0[i] = GizmoFindByName(world->gizmoSys2b0c, force_gizmotype_id, name);
        }
    }
    g_unk009c876c = 0;
}

struct Unk0050d590Force {
    u8 pad0[0x28];
    GAMEANIMSET_s *set; // 0x28
};

void FUN_0050d590(WORLDINFO_s *world) {
    i32 i;
    memset(g_unk009c87e8.tile, 0, 16);
    g_unk009c87e8.state = 0;
    g_unk009c87e8.select[0] = -1;
    g_unk009c87e8.select[1] = -1;
    g_unk009c87e8.timer = 0.0f;
    g_unk009c87e8.lit = 0;
    g_unk009c8756 = 0;
    g_unk009c875a = 0;
    g_unk009c8758 = 0;
    g_unk009c875c = 0;
    g_unk009c8754 = -1;
    g_unk009c8760 = 0;
    for (i = 0; i < g_unk009c87e8.count; i++) {
        NuSpecialSetVisibility(&g_unk009c87e8.dot_off[i], 1);
        NuSpecialSetVisibility(&g_unk009c87e8.dot_flash[i], 0);
        NuSpecialSetVisibility(&g_unk009c87e8.dot_finish[i], 0);
    }
    g_unk009c87e8.message_3e0 = SetGizAIMessage(gizaimessagesys, "NextDiscoTile", 0.0f, NULL);
    g_unk009c87e8.message_3e4 = SetGizAIMessage(gizaimessagesys, "DiscoComplete", 0.0f, NULL);
    for (i = 0; i < 3; i++) {
        NuSpecialSetVisibility(&g_unk009c8c58[i], 0);
        if (netclient == 0) {
            GizmoSetVisibility(world->gizmoSys2b0c, g_unk009c8ce0[i], 1, 0);
            if (g_unk009c8ce0[i] != NULL && ((Unk0050d590Force *)g_unk009c8ce0[i]->object)->set->state == 0) {
                GizmoActivate(world->gizmoSys2b0c, g_unk009c8ce0[i], 1, 0);
            }
        }
    }
}

static i32 PickNextDiscoTile(i32 value, i32 exclude) {
    i32 list[16];
    i32 count = 0;
    i32 i;
    for (i = 0; i < g_unk009c87e8.count; i++) {
        if (i != exclude && g_unk009c87e8.tile[i] == value) {
            list[count++] = i;
        }
    }
    if (count != 0) {
        return list[NuRand(0) % count];
    }
    return -1;
}

static void FUN_0050d7b0(WORLDINFO_s *world) {
    i32 i;
    for (i = 0; i < g_unk009c87e8.count; i++) {
        i32 bit = 1 << i;
        NuSpecialSetVisibility(&g_unk009c87e8.dot_off[i], 0);
        NuSpecialSetVisibility(&g_unk009c87e8.dot_flash[i], 0);
        NuSpecialSetVisibility(&g_unk009c87e8.dot_select[i], 0);
        NuSpecialSetVisibility(&g_unk009c87e8.dot_on[i], 0);
        NuSpecialSetVisibility(&g_unk009c87e8.dot_finish[i], 0);
        if (bit & g_unk009c875e) {
            PlaySfx("Puzzle_Simon_Light", (nuvec_s *)&NuSpecialGetDrawMtx(&g_unk009c87e8.dot_finish[i])->m30);
        }
    }
    if (g_unk009c8760 != 0) {
        for (i = 0; i < 3; i++) {
            NuSpecialSetVisibility(&g_unk009c8c58[i], 1);
            GizmoSetVisibility(world->gizmoSys2b0c, g_unk009c8ce0[i], 0, 0);
        }
        NuSpecialSetVisibility(&g_unk009c8bf8, 1);
        NuSpecialSetVisibility(&g_unk009c8c04, 1);
        NuSpecialSetVisibility(&g_unk009c8bd0, 0);
        NuSpecialSetVisibility(&g_unk009c8bdc, 0);
        NuSpecialSetVisibility(&g_unk009c8c88, 0);
        NuSpecialSetVisibility(&g_unk009c8c94, 1);
        NuSpecialSetVisibility(&g_unk009c8774, 1);
        NuSpecialSetVisibility(&g_unk009c8780, 1);
        NuSpecialSetVisibility(&g_unk009c8c7c, 0);
        NuSpecialSetVisibility(&g_unk009c8cd4, 1);
        if (g_unk009c87e8.lit == 0) {
            PlaySfx("Kam_DiscoFloorPanelDone", NuSpecialGetDrawPos(&g_unk009c87e8.dot_off[i]));
            g_unk009c87e8.lit = 1;
        }
    } else {
        for (i = 0; i < 3; i++) {
            NuSpecialSetVisibility(&g_unk009c8c58[i], 0);
            GizmoSetVisibility(world->gizmoSys2b0c, g_unk009c8ce0[i], 1, 0);
        }
        NuSpecialSetVisibility(&g_unk009c8bf8, 0);
        NuSpecialSetVisibility(&g_unk009c8c04, 0);
        NuSpecialSetVisibility(&g_unk009c8bd0, 1);
        NuSpecialSetVisibility(&g_unk009c8bdc, 1);
        NuSpecialSetVisibility(&g_unk009c8c88, 1);
        NuSpecialSetVisibility(&g_unk009c8c94, 0);
        NuSpecialSetVisibility(&g_unk009c8774, 0);
        NuSpecialSetVisibility(&g_unk009c8780, 0);
        NuSpecialSetVisibility(&g_unk009c8cd4, 0);
        NuSpecialSetVisibility(&g_unk009c8c7c, 1);
    }
}

#define DISCO_SYS(WORLD) ((LevelAISysAreas *)(WORLD)->aiSys2bf8)

struct LevelAISysAreas {
    u8 pad0[0x244];
    AIAREA_s *areas; // 0x244
    u8 pad248[0x1698 - 0x248];
    GameObject_s *player_1; // 0x1698
    GameObject_s *player_2; // 0x169c
};

void FUN_0050daa0(WORLDINFO_s *world) {
    i32 i;
    i32 tile;
    i32 on[2];
    g_unk009c875e = 0;
    SetGizAIMessage(gizaimessagesys, "NextDiscoTile", 0.0f, g_unk009c87e8.message_3e0);
    SetGizAIMessage(gizaimessagesys, "DiscoComplete", 0.0f, g_unk009c87e8.message_3e4);
    switch (g_unk009c87e8.state) {
        case 2:
            SetGizAIMessage(gizaimessagesys, "DiscoComplete", 1.0f, g_unk009c87e8.message_3e4);
            g_unk009c8760 = 1;
            if (!((DISCO_SYS(world)->player_1 != NULL &&
                   (g_unk009c87e8.area != NULL &&
                    ((1 << (g_unk009c87e8.area - DISCO_SYS(world)->areas)) & DISCO_SYS(world)->player_1->area_mask) != 0)) ||
                  (DISCO_SYS(world)->player_2 != NULL &&
                   (g_unk009c87e8.area != NULL &&
                    ((1 << (g_unk009c87e8.area - DISCO_SYS(world)->areas)) & DISCO_SYS(world)->player_1->area_mask) != 0)))) {
                FUN_0050d590(world);
                return;
            }
            for (i = 0; i < g_unk009c87e8.count; i++) {
                g_unk009c87e8.tile[i] = 4;
            }
            g_unk009c87e8.timer = g_unk009c87e8.timer + FRAMETIME;
            if (g_unk009c87e8.timer > 20.0f) {
                FUN_0050d590(world);
                return;
            }
            break;
        case 1:
            tile = -1;
            for (i = 0; i < 2; i++) {
                i32 old = g_unk009c87e8.tile[g_unk009c87e8.select[i]];
                g_unk009c87e8.tile[g_unk009c87e8.select[i]] = 1;
                on[i] = 0;
                nuvec_s *pos = NuSpecialGetPos(&g_unk009c87e8.dot_flash[g_unk009c87e8.select[i]]);
                for (i32 j = 0; j < 8; j++) {
                    GameObject_s *obj = Player[j];
                    if (obj != 0 && (obj->flags1fc & 1) != 0 && (obj->flags1fc & 0x1000) != 0 && obj->b24d != 0) {
                        f32 dx = pos->x - obj->position.x;
                        f32 dy = pos->y - obj->position.y;
                        f32 dz = pos->z - obj->position.z;
                        f32 dist = dx * dx + dy * dy + dz * dz;
                        if (dist < g_unk0091cc48 * g_unk0091cc48) {
                            on[i] = 1;
                            g_unk009c87e8.tile[g_unk009c87e8.select[i]] = 2;
                            if (obj == player) {
                                tile = g_unk009c87e8.select[i];
                            }
                            break;
                        }
                    }
                }
                if (old != g_unk009c87e8.tile[g_unk009c87e8.select[i]] && g_unk009c87e8.tile[g_unk009c87e8.select[i]] == 2) {
                    g_unk009c875e |= 1 << g_unk009c87e8.select[i];
                }
            }
            if (on[0] != 0 && on[1] != 0) {
                g_unk009c87e8.timer = 0.0f;
                g_unk009c87e8.tile[g_unk009c87e8.select[0]] = 3;
                g_unk009c87e8.tile[g_unk009c87e8.select[1]] = 3;
                g_unk009c87e8.select[0] = PickNextDiscoTile(0, -1);
                g_unk009c87e8.select[1] = PickNextDiscoTile(0, g_unk009c87e8.select[0]);
                if (g_unk009c87e8.select[0] != -1 && g_unk009c87e8.select[1] != -1) {
                    g_unk009c87e8.tile[g_unk009c87e8.select[0]] = 1;
                    g_unk009c87e8.tile[g_unk009c87e8.select[1]] = 1;
                } else {
                    g_unk009c87e8.state = 2;
                    for (i = 0; i < g_unk009c87e8.count; i++) {
                        g_unk009c87e8.tile[i] = 0;
                    }
                }
                break;
            }
            g_unk009c87e8.timer = g_unk009c87e8.timer + FRAMETIME;
            if (g_unk009c87e8.timer > g_unk0091cc44) {
                g_unk009c87e8.timer = 0.0f;
                for (i = 0; i < 2; i++) {
                    i32 r = PickNextDiscoTile(3, -1);
                    if (r != -1) {
                        g_unk009c87e8.tile[r] = 0;
                    }
                }
            }
            if (player2 == 0) {
                GameObject_s *other = Player[0];
                if (player == other) {
                    other = Player[1];
                }
                if (other != 0) {
                    if (tile == g_unk009c87e8.select[0]) {
                        SetGizAIMessage(gizaimessagesys, "NextDiscoTile", (f32)(g_unk009c87e8.select[1] + 1), g_unk009c87e8.message_3e0);
                    } else if (tile == g_unk009c87e8.select[1]) {
                        SetGizAIMessage(gizaimessagesys, "NextDiscoTile", (f32)(g_unk009c87e8.select[0] + 1), g_unk009c87e8.message_3e0);
                    }
                }
            }
            break;
        case 0:
            if (GizBuildIt_AtEnd(g_unk009c3098[0]) && GizBuildIt_AtEnd(g_unk009c3098[1]) && GizBuildIt_AtEnd(g_unk009c3098[2]) &&
                GizBuildIt_AtEnd(g_unk009c3098[3])) {
                if ((DISCO_SYS(world)->player_1 != NULL &&
                     (g_unk009c87e8.area != NULL &&
                      ((1i64 << (g_unk009c87e8.area - DISCO_SYS(world)->areas)) & DISCO_SYS(world)->player_1->area_mask) != 0)) ||
                    (DISCO_SYS(world)->player_2 != NULL &&
                     (g_unk009c87e8.area != NULL &&
                      ((1i64 << (g_unk009c87e8.area - DISCO_SYS(world)->areas)) & DISCO_SYS(world)->player_1->area_mask) != 0))) {
                    g_unk009c87e8.timer = 0.0f;
                    g_unk009c8760 = 0;
                    g_unk009c87e8.state = 1;
                    g_unk009c87e8.select[0] = PickNextDiscoTile(0, -1);
                    g_unk009c87e8.select[1] = PickNextDiscoTile(0, g_unk009c87e8.select[0]);
                    if (g_unk009c87e8.select[0] != -1 && g_unk009c87e8.select[1] != -1) {
                        g_unk009c87e8.tile[g_unk009c87e8.select[0]] = 1;
                        g_unk009c87e8.tile[g_unk009c87e8.select[1]] = 1;
                    }
                }
            }
            break;
    }
    g_unk009c875c = 0;
    g_unk009c8754 = 0;
    g_unk009c8756 = 0;
    g_unk009c8758 = 0;
    g_unk009c875a = 0;
    for (i = 0; i < g_unk009c87e8.count; i++) {
        switch (g_unk009c87e8.tile[i]) {
            case 0:
                g_unk009c8754 |= 1 << i;
                break;
            case 1:
                g_unk009c8756 |= 1 << i;
                break;
            case 2:
                g_unk009c8758 |= 1 << i;
                break;
            case 3:
                g_unk009c875c |= 1 << i;
                break;
            case 4:
                g_unk009c875a |= 1 << i;
                break;
        }
    }
    FUN_0050d7b0(world);
}

void FUN_0050e280(WORLDINFO_s *world) {
    for (i32 i = 0; i < g_unk009c87e8.count; i++) {
        numtx_s matrix = *NuSpecialGetDrawMtx(&g_unk009c87e8.dot_finish[i]);
        i32 bit = 1 << i;
        if (bit & g_unk009c875a) {
            NuSpecialDrawAt(&g_unk009c87e8.dot_finish[i], &matrix);
        } else if (bit & g_unk009c875c) {
            NuSpecialDrawAt(&g_unk009c87e8.dot_on[i], &matrix);
        } else if (bit & g_unk009c8758) {
            NuSpecialDrawAt(&g_unk009c87e8.dot_select[i], &matrix);
        } else if (bit & g_unk009c8756) {
            NuSpecialDrawAt(&g_unk009c87e8.dot_flash[i], &matrix);
        } else if (bit & g_unk009c8754) {
            NuSpecialDrawAt(&g_unk009c87e8.dot_off[i], &matrix);
        }
    }
}
