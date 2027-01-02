// legogame/unk_00506590.cpp: the plane bombing, take-over and rat levels.
#include "legogame/levels_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
void Blowup_Reset(GIZMOBLOWUP_s *blowup);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
extern "C" void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);
void AddVariableShotDebrisEffectTimed3(i32 effect, nuvec_s *position, nuvec_s *direction, i32 count, f32 time, numtx_s *a, numtx_s *b);
extern "C" void GameAnimSet_SetVisibility(GAMEANIMSET_s *set, i32 visible);
extern "C" i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *set);
extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void NuSpecialSetDrawPos(nuhspecial_s *sp, nuvec_s *position);
extern "C" void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" i32 GetSfxId(const char *name);
extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 volume);
extern "C" i32 qrand(void);
extern "C" u32 NuRandInt(void);
extern "C" i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 a, i32 b);
extern "C" LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);
extern "C" void InitSurfaceInfo(GameObject_s *obj);
extern "C" i32 SetObjOnSurface(GameObject_s *obj, i32 mode);
extern "C" void KillParts(GameObject_s *obj, i32 a, i32 b, i32 c, f32 d, i32 e, i32 f, f32 g);
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 mode);
void TakeOverGameObject(GameObject_s *player, GameObject_s *target, i32 a, i32 b);
nuvec_s *FUN_00443600(char *sys, nuvec_s *position);
void FUN_004e1a20(i16 *ids, u8 *found, f32 *alphas, i32 count, nuhspecial_s *special, nuhspecial_s *found_special);
void FUN_0060cd40(f32 *position, f32 radius);
extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

extern i32 flock_gizmotype_id;
extern i32 g_unk00aae218;
extern f32 g_unk0099d6fc[2];
extern AILOCATOR_s *g_unk009c3394[2][4];
i32 ActionFromName(const char *name);
struct ANIMPACKET_s;
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern i32 g_unk00933ea0;
extern "C" nuvec_s plr_lastpos;
extern LEVELDATA_s *g_unk009c3904;
extern LEVELDATA_s *g_unk009c390c;
extern LEVELDATA_s *g_unk009c3914;
extern LEVELDATA_s *g_unk009c3918;

// Where the plane is heard, and the bombing's locators, timers and states.
static nuvec_s g_unk009c6a80;
static f32 g_unk009c6a94[3];
static GameObject_s *g_unk009c6b20[2];
static AILOCATORSET_s *g_unk009c6b2c[6];
static AILOCATOR_s *g_unk009c6b54;
static AILOCATOR_s *g_unk009c6b58;
static GameObject_s *g_unk009c6b5c;
static GIZMOBLOWUP_s *g_unk009c6b60;
static GIZAIMESSAGE_s *g_unk009c6b64;
static i8 g_unk009c6b90[3];
static AILOCATOR_s *g_unk009c6b94[3];
static f32 g_unk009c6ba0[2];
// The character each player rides.
static i32 g_unk009c6ba8[2];

static void VuVecSet_00506590(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00506590(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00506590(v, x, y, z, w);
}

void Unk_005065c0(void) {
}

// Member layout from AIBugPit.cpp.
struct Unk4fb7a0 {
    Unk4fb7a0 *FUN_004fb7a0();
};

struct Unk00693d30Member {
    u8 data[0x4ac - 0x1c];

    Unk00693d30Member() {
        ((Unk4fb7a0 *)this)->FUN_004fb7a0();
    }
};

struct Unk00693d30Pair {
    i32 a;
    i32 b;

    Unk00693d30Pair() : a(0), b(0) {
    }
};

struct Unk00693d30 {
    Unk00693d30Pair p0;
    Unk00693d30Pair p1;
    i32 f10;
    u8 pad14[8];
    Unk00693d30Member member;
    u8 f4ac;

    Unk00693d30();

    ~Unk00693d30() {
    }
};

struct Unk005065d0 {
    u8 pad00[2];
    u8 f02; // 0x02
    u8 pad03[0x30 - 0x03];
    Unk00693d30 member; // 0x30

    Unk005065d0();
};

Unk005065d0::Unk005065d0() : f02(0) {
}

Unk00693d30 g_unk009c7740;
Unk00693d30 g_unk009c7cf0;
Unk00693d30 g_unk009c6be0;
Unk00693d30 g_unk009c7190;
Unk00693d30 g_unk009c92e0;
Unk00693d30 g_unk009c8d30;
Unk00693d30 g_unk009c9d20;
Unk00693d30 g_unk009ca2d0;

BugPitLevel_0064ed50::BugPitLevel_0064ed50() {
    loaded = 0;
}

void Unk_005065f0(void) {
}

// A free locator of the set within radius of player 1, at random.
AILOCATOR_s *FUN_00506600(WORLDINFO_s *world, AILOCATORSET_s *set, f32 radius) {
    i32 count = 0;
    if (set == NULL) {
        return NULL;
    }
    for (i32 i = 0; i < set->locator_count; i++) {
        LevelAISys *sys = (LevelAISys *)world->aiSys2bf8;
        AILOCATOR_s *locator = &sys->locators[set->locator_entries[i]];
        i32 unused = 1;
        for (i32 j = 0; j < 3; j++) {
            if (g_unk009c6b94[j] == locator) {
                unused = 0;
            }
        }
        if (unused && NuVecDistSqr(&sys->player_1->v80, &locator->position, NULL) <= radius) {
            count++;
        }
    }
    if (count) {
        i32 pick = NuRandInt() % count;
        i32 n = 0;
        for (i32 i = 0; i < set->locator_count; i++) {
            LevelAISys *sys = (LevelAISys *)world->aiSys2bf8;
            AILOCATOR_s *locator = &sys->locators[set->locator_entries[i]];
            i32 unused = 1;
            for (i32 j = 0; j < 3; j++) {
                if (g_unk009c6b94[j] == locator) {
                    unused = 0;
                }
            }
            if (unused && NuVecDistSqr(&sys->player_1->v80, &locator->position, NULL) <= radius) {
                if (pick == n) {
                    return locator;
                }
                n++;
            }
        }
    }
    return NULL;
}

static void FUN_005067b0(WORLDINFO_s *world) {
    for (i32 i = 0; i < 3; i++) {
        g_unk009c6b90[i] = 6;
        g_unk009c6a94[i] = 5.0f;
        g_unk009c6b94[i] = NULL;
        LevBlowUp[i]->initial_position.z = LevBlowUp[i]->initial_position.y = LevBlowUp[i]->initial_position.x = 1000000000.0f;
        GizmoBlowup_SetVisibility(LevBlowUp[i], 0);
        LevBlowUp[i]->activated = 0;
        LevBlowUp[i]->b16 = 1;
    }
}

#define IN_AREA(OBJECT, AREA)                                                                                                              \
    ((OBJECT) != NULL && (AREA)->owner != NULL && ((OBJECT)->area_mask & ((unsigned __int64)1 << ((AREA) - (AREA)->owner->areas))) != 0)

// Drops flares and bombs on whichever of the level's bombing areas a player is in.
static void FUN_00506860(WORLDINFO_s *world, i32 area_count, f32 radius, f32 delay) {
    i32 area = -1;
    i32 idle = 1;
    for (i32 i = 0; i < 3; i++) {
        if (g_unk009c6b90[i] != 0) {
            idle = 0;
        }
    }
    for (i32 i = 0; i < area_count; i++) {
        if (LevArea[i] != NULL) {
            LevelAISys *sys = (LevelAISys *)world->aiSys2bf8;
            if (IN_AREA(sys->player_1, LevArea[i])) {
                area = i;
            }
            if (IN_AREA(sys->player_2, LevArea[i])) {
                area = i;
            }
        }
    }
    if (idle) {
        if (area == -1) {
            return;
        }
        i32 near_one = qrand() / 0x5556;
        for (i32 i = 0; i < 3; i++) {
            i32 tries = 0;
            AILOCATOR_s *locator = NULL;
            if (i == near_one) {
                while (locator == NULL && tries < 20) {
                    locator = FUN_00506600(world, g_unk009c6b2c[area], tries * 0.25);
                    tries++;
                }
                if (locator == NULL) {
                    locator = FUN_00506600(world, g_unk009c6b2c[area], radius);
                }
            } else {
                while (locator == NULL && tries < 20) {
                    locator = FUN_00506600(world, g_unk009c6b2c[area], tries * 1.25 * radius);
                    tries++;
                }
            }
            g_unk009c6b94[i] = locator;
            if (locator != NULL) {
                GIZSPECIAL_s *flare = (GIZSPECIAL_s *)LevGizmo[i]->object;
                GIZSPECIAL_s *bomb = (GIZSPECIAL_s *)LevGizmo[i + 3]->object;
                nuvec_s *position = NuSpecialGetDrawPos(&flare->set->objects->special);
                if (position != NULL) {
                    position->x = locator->position.x;
                    position->y = locator->position.y + 5.41200018f + 0.1f;
                    position->z = locator->position.z;
                    NuSpecialSetDrawPos(&flare->set->objects->special, position);
                }
                GameAnimSet_SetVisibility(flare->set, 0);
                position = NuSpecialGetDrawPos(&bomb->set->objects->special);
                if (position != NULL) {
                    position->x = locator->position.x;
                    position->y = locator->position.y + 5.41200018f + 0.1f;
                    position->z = locator->position.z;
                    NuSpecialSetDrawPos(&bomb->set->objects->special, position);
                }
                GameAnimSet_SetVisibility(bomb->set, 0);
                if (LevBlowUp[i] != NULL) {
                    LevBlowUp[i]->initial_position.x = locator->position.x;
                    LevBlowUp[i]->initial_position.y = locator->position.y + 0.1f;
                    LevBlowUp[i]->initial_position.z = locator->position.z;
                    LevBlowUp[i]->activated = 0;
                    LevBlowUp[i]->b16 = 1;
                    GizmoBlowup_SetVisibility(LevBlowUp[i], 0);
                }
                g_unk009c6a94[i] = 5.0f;
                g_unk009c6a80.y = locator->position.y + 5.41200018f + 0.1f;
                g_unk009c6a80.x = g_unk009c6a80.z = -30.0f;
            }
            g_unk009c6b90[i] = 1;
        }
    } else {
        for (i32 i = 0; i < 3; i++) {
            if (LevGizmo[i] == NULL || LevGizmo[i + 3] == NULL) {
                continue;
            }
            GIZSPECIAL_s *flare = (GIZSPECIAL_s *)LevGizmo[i]->object;
            GIZSPECIAL_s *bomb = (GIZSPECIAL_s *)LevGizmo[i + 3]->object;
            switch (g_unk009c6b90[i]) {
                case 1:
                    g_unk009c6a94[i] -= FRAMETIME;
                    if (i == 0) {
                        g_unk009c6a80 = Player[0]->position;
                        g_unk009c6a80.y += 2.5;
                        GameAudio_PlaySfxById(GetSfxId("plane_flyby"), &g_unk009c6a80, 0, 0);
                        if (ParticlesPerSecond(10.0f, FRAMETIME)) {
                            NewRumbleAllPlayers(qrand() * PlayerRandomScale * 0.25, 0.0f, 0, 0);
                        }
                    }
                    if (g_unk009c6a94[i] < 0.0f) {
                        if (i != 0) {
                            g_unk009c6a94[i] = qrand() * PlayerRandomScale * 0.5 + g_unk009c6a94[i - 1];
                        } else {
                            g_unk009c6a94[0] = qrand() * PlayerRandomScale * 0.5 + 0.1f;
                        }
                        g_unk009c6b90[i] = 3;
                    }
                    break;
                case 2:
                    if (g_unk009c6a94[i] > 0.0f) {
                        g_unk009c6a94[i] -= FRAMETIME;
                        if (g_unk009c6a94[i] <= 0.0f) {
                            g_unk009c6a94[i] = 0.0f;
                            GameAnimSet_SetVisibility(flare->set, 1);
                            GameAnimSet_JumpToStart(flare->set);
                            GameAnimSet_Play(flare->set, 0.5f, 0);
                        }
                    }
                    if (g_unk009c6a94[i] == 0.0f && flare->set->state == 2) {
                        g_unk009c6b90[i] = 3;
                        g_unk009c6a94[i] = qrand() * PlayerRandomScale * 60.0 + 0.1f;
                    }
                    break;
                case 3:
                    if (g_unk009c6a94[i] > 0.0f) {
                        g_unk009c6a94[i] -= FRAMETIME;
                        if (g_unk009c6a94[i] < 0.0f) {
                            g_unk009c6a94[i] = 0.0f;
                            GameAnimSet_SetVisibility(bomb->set, 1);
                            GameAnimSet_JumpToStart(bomb->set);
                            GameAnimSet_Play(bomb->set, 0.5f, 0);
                        }
                    }
                    if (g_unk009c6a94[i] == 0.0f && bomb->set->state == 2) {
                        g_unk009c6b90[i] = 4;
                    }
                    break;
                case 4:
                    GameAnimSet_SetVisibility(flare->set, 0);
                    GameAnimSet_SetVisibility(bomb->set, 0);
                    if (LevBlowUp[i] != NULL) {
                        Blowup_Reset(LevBlowUp[i]);
                    }
                    g_unk009c6b90[i] = 5;
                    g_unk009c6a94[i] = qrand() * PlayerRandomScale * 4.0 + 2.0;
                    break;
                case 5:
                    g_unk009c6a94[i] -= FRAMETIME;
                    AddVariableShotDebrisEffectTimed3(((i32 **)world->p138)[2][0xe4c / 4], &LevBlowUp[i]->mid_position, &v010, 60,
                                                      FRAMETIME, NULL, NULL);
                    AddVariableShotDebrisEffectTimed3(((i32 **)world->p138)[2][0x5b4 / 4], &LevBlowUp[i]->mid_position, &v010, 30,
                                                      FRAMETIME, NULL, NULL);
                    if (g_unk009c6a94[i] < 0.0f) {
                        GizmoBlowupBlowup(LevBlowUp[i], 1, -1, -1, NULL, 1);
                        g_unk009c6a94[i] = delay;
                        g_unk009c6b90[i] = 6;
                    }
                    break;
                case 6:
                    g_unk009c6a94[i] -= FRAMETIME;
                    if (g_unk009c6a94[i] < 0.0f) {
                        g_unk009c6a94[i] = 0.0f;
                        g_unk009c6b90[i] = 0;
                    }
                    break;
            }
        }
    }
}

i32 FUN_00507240(WORLDINFO_s *world) {
    if (world != NULL && world->current_level == g_unk009c3904) {
        GIZAIMESSAGE_s *message = CheckGizAIMessage(gizaimessagesys, "plrAttackedVogel", NULL);
        if (message != NULL && message->value == 0.0f) {
            return 1;
        }
    }
    return 0;
}

i32 FUN_005072a0(WORLDINFO_s *world) {
    if (world != NULL && world->current_level == g_unk009c3904) {
        GIZAIMESSAGE_s *message = CheckGizAIMessage(gizaimessagesys, "plrAttackedVogel", NULL);
        if (message != NULL && message->value == 1.0f) {
            return 1;
        }
    }
    return 0;
}

void FUN_00507300(WORLDINFO_s *world) {
    LevArea[0] = AISysFindArea(world->aiSys2bf8, "Bomb_Area_1");
    LevArea[1] = AISysFindArea(world->aiSys2bf8, "Bomb_Area_2");
    LevArea[2] = AISysFindArea(world->aiSys2bf8, "Bomb_Area_3");
    LevArea[3] = AISysFindArea(world->aiSys2bf8, "Bomb_Area_4");
    g_unk009c6b2c[0] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet1");
    g_unk009c6b2c[1] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet2");
    g_unk009c6b2c[2] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet3");
    g_unk009c6b2c[3] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet4");
    LevGizmo[0] = createGizSpecial(world, "Flare1");
    LevGizmo[1] = createGizSpecial(world, "Flare2");
    LevGizmo[2] = createGizSpecial(world, "Flare3");
    LevGizmo[3] = createGizSpecial(world, "Bomb1");
    LevGizmo[4] = createGizSpecial(world, "Bomb2");
    LevGizmo[5] = createGizSpecial(world, "Bomb3");
    LevBlowUp[0] = GizmoBlowUp_FindByName(world, "bombEX1");
    LevBlowUp[1] = GizmoBlowUp_FindByName(world, "bombEX2");
    LevBlowUp[2] = GizmoBlowUp_FindByName(world, "bombEX3");
    FUN_005067b0(world);
}

void FUN_005074b0(WORLDINFO_s *world) {
    FUN_00506860(world, 4, 1000000000.0f, 10.0f);
}

void FUN_005074e0(WORLDINFO_s *world) {
    LevArea[0] = AISysFindArea(world->aiSys2bf8, "BombArea1");
    LevArea[1] = AISysFindArea(world->aiSys2bf8, "BombArea2");
    LevArea[2] = AISysFindArea(world->aiSys2bf8, "BombArea3");
    LevArea[3] = AISysFindArea(world->aiSys2bf8, "BombArea4");
    g_unk009c6b2c[0] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet_1");
    g_unk009c6b2c[1] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet_2");
    g_unk009c6b2c[2] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet_3");
    g_unk009c6b2c[3] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet_4");
    LevGizmo[0] = createGizSpecial(world, "Flare1");
    LevGizmo[1] = createGizSpecial(world, "Flare2");
    LevGizmo[2] = createGizSpecial(world, "Flare3");
    LevGizmo[3] = createGizSpecial(world, "Bomb1");
    LevGizmo[4] = createGizSpecial(world, "Bomb2");
    LevGizmo[5] = createGizSpecial(world, "Bomb3");
    LevBlowUp[0] = GizmoBlowUp_FindByName(world, "bombEX1");
    LevBlowUp[1] = GizmoBlowUp_FindByName(world, "bombEX2");
    LevBlowUp[2] = GizmoBlowUp_FindByName(world, "bombEX3");
    FUN_005067b0(world);
}

void FUN_00507690(WORLDINFO_s *world) {
    FUN_00506860(world, 4, 2.5f, 7.5f);
}

struct FlockGizmo_005076c0 {
    u8 pad0[0x1a8];
    u16 flags; // 0x1a8
};

void FUN_005076c0(WORLDINFO_s *world) {
    LevArea[0] = AISysFindArea(world->aiSys2bf8, "BombSet1");
    LevArea[1] = AISysFindArea(world->aiSys2bf8, "BombSet2");
    LevArea[2] = AISysFindArea(world->aiSys2bf8, "BombSet3");
    LevArea[3] = AISysFindArea(world->aiSys2bf8, "BombSet4");
    LevArea[4] = AISysFindArea(world->aiSys2bf8, "BombSet5");
    LevArea[5] = AISysFindArea(world->aiSys2bf8, "BombSet6");
    LevArea[6] = AISysFindArea(world->aiSys2bf8, "Stream_C");
    g_unk009c6b2c[0] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet1");
    g_unk009c6b2c[1] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet2");
    g_unk009c6b2c[2] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet3");
    g_unk009c6b2c[3] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet4");
    g_unk009c6b2c[4] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet5");
    g_unk009c6b2c[5] = AIPathFindLocatorSet(world->aiSys2bf8, "BombSet6");
    LevGizmo[0] = createGizSpecial(world, "Flare1");
    LevGizmo[1] = createGizSpecial(world, "Flare2");
    LevGizmo[2] = createGizSpecial(world, "Flare3");
    LevGizmo[3] = createGizSpecial(world, "Bomb1");
    LevGizmo[4] = createGizSpecial(world, "Bomb2");
    LevGizmo[5] = createGizSpecial(world, "Bomb3");
    LevBlowUp[0] = GizmoBlowUp_FindByName(world, "bombEX1");
    LevBlowUp[1] = GizmoBlowUp_FindByName(world, "bombEX2");
    LevBlowUp[2] = GizmoBlowUp_FindByName(world, "bombEX3");
    LevGizmo[6] = (GIZMO_s *)GizmoFindByName(world->gizmoSys2b0c, flock_gizmotype_id, "FLOCK1");
    LevGizmo[7] = (GIZMO_s *)GizmoFindByName(world->gizmoSys2b0c, flock_gizmotype_id, "FLOCK2");
    LevGizmo[8] = (GIZMO_s *)GizmoFindByName(world->gizmoSys2b0c, flock_gizmotype_id, "FLOCK3");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "flock1Triggered", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "flock2Triggered", NULL);
    LevAIMessage[2] = CheckGizAIMessage(gizaimessagesys, "flock3Triggered", NULL);
    for (i32 i = 0; i < 3; i++) {
        if (LevAIMessage[i] != NULL && LevAIMessage[i]->value == 1.0f && LevGizmo[i + 6] != NULL) {
            FlockGizmo_005076c0 *flock = (FlockGizmo_005076c0 *)LevGizmo[i + 6]->object;
            if (flock != NULL) {
                flock->flags &= ~2;
                flock->flags |= 4;
            }
        }
    }
    NuSpecialFind(world->scn140, LevHSpecial, "Icon_Seagul", 0);
    FUN_005067b0(world);
}

void FUN_00507ac0(WORLDINFO_s *world) {
    if (GameTimer.time_elapsed > 10.0f) {
        FUN_00506860(world, 6, 1.5f, 5.0f);
    }
}

#define LEVEL_ID(LEVEL) (*(i16 *)((u8 *)(LEVEL) + 0x62))

void FUN_00507b10(WORLDINFO_s *world) {
    if (!(LevArea[6] != NULL && GameTimer.time_elapsed >= 0.1f)) {
        return;
    }
    if (IN_AREA(((LevelAISys *)world->aiSys2bf8)->player_1, LevArea[6])) {
        if (g_unk009c390c != NULL) {
            g_unk00933ea0 = LEVEL_ID(g_unk009c390c);
        }
    } else if (FreePlay) {
        if (g_unk009c3918 != NULL) {
            g_unk00933ea0 = LEVEL_ID(g_unk009c3918);
        } else {
            LEVELDATA_s *level = Area_FindStatusLevel(world->area, NULL);
            if (level != NULL) {
                g_unk00933ea0 = LEVEL_ID(level);
            }
        }
    } else if (g_unk009c3914 != NULL) {
        g_unk00933ea0 = LEVEL_ID(g_unk009c3914);
    }
}

void FUN_00507c00(WORLDINFO_s *world) {
    i16 ids[3] = {-1, -1, -1};
    i32 count = 0;
    u8 found[3] = {0, 0, 0};
    if (LevAIMessage[0] != NULL && LevAIMessage[1] != NULL && LevAIMessage[2] != NULL) {
        i32 i;
        for (i = 0; i < 3; i++) {
            if (LevAIMessage[i]->value == 1.0f) {
                count++;
            }
        }
        for (i = 0; i < count; i++) {
            found[i] = 1;
        }
        for (; count < 3; count++) {
            found[count] = 0;
        }
    } else {
        if (LevGizmo[6] != NULL) {
            found[0] =
                GizmoGetOutput(world->gizmoSys2b0c, LevGizmo[6], 0, 1) != 0 || GizmoGetOutput(world->gizmoSys2b0c, LevGizmo[6], 1, 1) != 0;
        }
        if (LevGizmo[7] != NULL) {
            found[1] =
                GizmoGetOutput(world->gizmoSys2b0c, LevGizmo[7], 0, 1) != 0 || GizmoGetOutput(world->gizmoSys2b0c, LevGizmo[7], 1, 1) != 0;
        }
        if (LevGizmo[8] != NULL) {
            found[2] =
                GizmoGetOutput(world->gizmoSys2b0c, LevGizmo[8], 0, 1) != 0 || GizmoGetOutput(world->gizmoSys2b0c, LevGizmo[8], 1, 1) != 0;
        }
    }
    FUN_004e1a20(ids, found, NULL, 3, LevHSpecial, NULL);
}

void FUN_00507e30(void) {
    if (LevGameObject[0] == NULL || LevGameObject[1] == NULL) {
        return;
    }
    for (i32 i = 0; i < 2; i++) {
        if (Player[i] != NULL) {
            if (*(i16 *)Player[i]->p50 == *(i16 *)LevGameObject[0]->p50) {
                g_unk009c6ba8[i] = *(i16 *)LevGameObject[0]->p50;
            } else if (*(i16 *)Player[i]->p50 == *(i16 *)LevGameObject[1]->p50) {
                g_unk009c6ba8[i] = *(i16 *)LevGameObject[1]->p50;
            } else {
                g_unk009c6ba8[i] = 0;
            }
        }
    }
}

// The angles and the AI path place of a locator.
#define TURN_TO_LOCATOR(OBJECT, LOCATOR)                                                                                                   \
    (OBJECT)->u246 = (LOCATOR)->y_rot;                                                                                                     \
    (OBJECT)->yaw58 = (LOCATOR)->y_rot;                                                                                                    \
    (OBJECT)->facing_angle = (LOCATOR)->y_rot;                                                                                             \
    *(AIPATHINFO *)&(OBJECT)->path = (LOCATOR)->path_info

// The AI packet of a vehicle.
#define PACKET(I) (*(u8 **)((u8 *)LevGameObject[I] + 4))

// Puts the ridden vehicles where the players left them when the level starts at
// section; the riders take them over again.
void FUN_00507f00(i32 section) {
    i32 placed = 0;
    AILOCATOR_s *locator_1 = AIPathFindLocator(WORLD->aiSys2bf8, "LOC_RETURN1");
    AILOCATOR_s *locator_2 = AIPathFindLocator(WORLD->aiSys2bf8, "LOC_RETURN2");
    i32 i;
    if (LevAIMessage[1] != NULL && LevAIMessage[1]->value > section) {
        if (locator_1 != NULL && LevGameObject[0] != NULL) {
            LevGameObject[0]->position = locator_1->position;
            TURN_TO_LOCATOR(LevGameObject[0], locator_1);
            placed = 1;
        }
        if (locator_2 != NULL && LevGameObject[1] != NULL) {
            LevGameObject[1]->position = locator_2->position;
            TURN_TO_LOCATOR(LevGameObject[1], locator_2);
            placed = 1;
        }
    } else if (LevAIMessage[1] != NULL && LevAIMessage[1]->value < section) {
        for (i = 0; i < 2; i++) {
            if (LevGameObject[i] != NULL) {
                if (!(((u8 *)LevGameObject[i])[0x484] & 8)) {
                    LevGameObject[i]->position = *FUN_00443600((char *)WORLD->aiSys2bf8, (nuvec_s *)PACKET(i));
                } else {
                    LevGameObject[i]->position = *(nuvec_s *)(PACKET(i) + 0xf8);
                }
#define CREATURE (((LevelAISys *)WORLD->aiSys2bf8)->creatures[PACKET(i)[0x138]])
                LevGameObject[i]->u246 = CREATURE.y_rot;
                LevGameObject[i]->yaw58 = CREATURE.y_rot;
                LevGameObject[i]->facing_angle = CREATURE.y_rot;
                *(AIPATHINFO *)&LevGameObject[i]->path = CREATURE.path_info;
#undef CREATURE
                placed = 1;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (Player[i] != NULL && g_unk009c6ba8[i] != 0 && LevGameObject[0] != NULL && LevGameObject[1] != NULL) {
                if (g_unk009c6ba8[i] == *(i16 *)LevGameObject[0]->p50) {
                    placed = 1;
                    LevGameObject[0]->position = Player[i]->position;
                } else if (g_unk009c6ba8[i] == *(i16 *)LevGameObject[1]->p50) {
                    placed = 1;
                    LevGameObject[1]->position = Player[i]->position;
                }
            }
        }
    }
    if (placed == 1) {
        for (i = 0; i < 2; i++) {
            if (Player[i] != NULL && g_unk009c6ba8[i] != 0 && LevGameObject[0] != NULL && LevGameObject[1] != NULL) {
                if (g_unk009c6ba8[i] == *(i16 *)LevGameObject[0]->p50) {
                    TakeOverGameObject(Player[i], LevGameObject[0], 0, 1);
                } else if (g_unk009c6ba8[i] == *(i16 *)LevGameObject[1]->p50) {
                    TakeOverGameObject(Player[i], LevGameObject[1], 0, 1);
                }
            }
        }
    }
}

void FUN_005083d0(WORLDINFO_s *world) {
    LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "bikeNside_1");
    LevGameObject[1] = GetNamedGameObject(world->aiSys2bf8, "motorbike_2");
    LevGameObject[2] = GetNamedGameObject(world->aiSys2bf8, "enemySpdBoat_1");
    LevGameObject[3] = GetNamedGameObject(world->aiSys2bf8, "enemySpdBoat_2");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "Init_A", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "InArea", NULL);
    LevBlowUp[0] = GizmoBlowUp_FindByName(world, "Boat_1");
    if (LevAIMessage[0] != NULL && LevAIMessage[1] != NULL) {
        if (LevAIMessage[0]->value == 1.0f && LevAIMessage[1]->value != 1.0f) {
            FUN_00507f00(1);
        } else {
            g_unk009c6ba8[1] = g_unk009c6ba8[0] = 0;
        }
    } else {
        g_unk009c6ba8[1] = g_unk009c6ba8[0] = 0;
    }
}

// The two vehicles are looked up again when they were not there at the start.
#define FIND_VEHICLES(WORLD)                                                                                                               \
    if (LevGameObject[0] == NULL) {                                                                                                        \
        LevGameObject[0] = GetNamedGameObject((WORLD)->aiSys2bf8, "bikeNside_1");                                                          \
    }                                                                                                                                      \
    if (LevGameObject[1] == NULL) {                                                                                                        \
        LevGameObject[1] = GetNamedGameObject((WORLD)->aiSys2bf8, "motorbike_2");                                                          \
    }

void FUN_00508500(WORLDINFO_s *world) {
    FIND_VEHICLES(world)
    if (LevBlowUp[0] != NULL && !(LevBlowUp[0]->output_flags & 1)) {
        if (LevGameObject[2] != NULL) {
            LevGameObject[2]->position.x = 2.44f;
            LevGameObject[2]->position.y = 0.93f;
            LevGameObject[2]->position.z = -1.78f;
        }
        if (LevGameObject[3] != NULL) {
            LevGameObject[3]->position.x = 2.92f;
            LevGameObject[3]->position.y = 0.93f;
            LevGameObject[3]->position.z = -0.73f;
        }
    }
    FUN_00507e30();
    if (player != NULL && player->b9db == 0x4b && (player == LevGameObject[0] || player == LevGameObject[1])) {
        ReleaseTakeOver(player, 0);
    }
    if (player2 != NULL && player2->b9db == 0x4b && (player2 == LevGameObject[0] || player2 == LevGameObject[1])) {
        ReleaseTakeOver(player2, 0);
    }
}

void FUN_00508660(WORLDINFO_s *world) {
    g_unk009c6ba0[1] = g_unk009c6ba0[0] = 0.0f;
    g_unk009c6b20[1] = g_unk009c6b20[0] = NULL;
    LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "bikeNside_1");
    LevGameObject[1] = GetNamedGameObject(world->aiSys2bf8, "motorbike_2");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "Init_A", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "InArea", NULL);
    if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 1.0f) {
        FUN_00507f00(2);
    } else {
        g_unk009c6ba8[0] = g_unk009c6ba8[1] = 0;
    }
    LevArea[0] = AISysFindArea(WORLD->aiSys2bf8, "AREA1");
    LevArea[1] = AISysFindArea(WORLD->aiSys2bf8, "AREA2");
    LevArea[2] = AISysFindArea(WORLD->aiSys2bf8, "AREA3");
    LevArea[3] = AISysFindArea(WORLD->aiSys2bf8, "AREA4");
    LevArea[4] = AISysFindArea(WORLD->aiSys2bf8, "AREA5");
    g_unk009c3394[0][0] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC1_A");
    g_unk009c3394[0][1] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC2_A");
    g_unk009c3394[0][2] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC3_A");
    g_unk009c3394[0][3] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC4_A");
    g_unk009c3394[1][0] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC1_B");
    g_unk009c3394[1][1] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC2_B");
    g_unk009c3394[1][2] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC3_B");
    g_unk009c3394[1][3] = AIPathFindLocator(WORLD->aiSys2bf8, "LOC4_B");
}

// A vehicle left in the water goes back to its last safe position.
#define RETURN_TO_SAFE_POSITION(I)                                                                                                         \
    KillParts(LevGameObject[I], -1, -1, 1, 0.0f, 0, 0, 0.0f);                                                                              \
    LevGameObject[I]->position = LevGameObject[I]->last_safe_position;                                                                     \
    LevGameObject[I]->position.y += 0.5;                                                                                                   \
    LevGameObject[I]->respawn_position = LevGameObject[I]->position;                                                                       \
    LevGameObject[I]->last_safe_position = LevGameObject[I]->respawn_position;                                                             \
    LevGameObject[I]->saved_position = LevGameObject[I]->last_safe_position;                                                               \
    LevGameObject[I]->velocity = v000;                                                                                                     \
    g_unk009c6ba0[I] = 0.0f

void FUN_00508910(WORLDINFO_s *world) {
    FIND_VEHICLES(world)
    FUN_00507e30();
    for (i32 i = 0; i < 2; i++) {
        GameObject_s *rider;
        if (LevGameObject[i] != NULL && (rider = LevGameObject[i]->p1158) != NULL) {
            g_unk009c6ba0[i] = 0.0f;
            g_unk009c6b20[i] = rider;
        } else if (LevGameObject[i] != NULL && g_unk009c6b20[i] != NULL) {
            if (LevGameObject[i]->b24f == 6) {
                if (g_unk009c6ba0[i] > 1.5f) {
                    RETURN_TO_SAFE_POSITION(i);
                } else {
                    g_unk009c6ba0[i] += FRAMETIME;
                }
            } else {
                for (i32 j = 0; j < 5; j++) {
                    if (g_unk009c6b20[i]->area_mask != 0 && LevArea[j] != NULL && LevArea[j]->owner != NULL &&
                        LevArea[j]->owner->areas != NULL) {
                        __int64 bit = 1 << (LevArea[j] - LevArea[j]->owner->areas);
                        if (g_unk009c6b20[i]->area_mask & bit) {
                            if (LevGameObject[i]->area_mask & bit) {
                                g_unk009c6ba0[i] = 0.0f;
                            } else if (g_unk009c6ba0[i] > 2.0f && j < 4) {
                                LevGameObject[i]->position = g_unk009c3394[i][j]->position;
                                TURN_TO_LOCATOR(LevGameObject[i], g_unk009c3394[i][j]);
                                LevGameObject[i]->v98 = LevGameObject[i]->position;
                                LevGameObject[i]->v80 = LevGameObject[i]->v98;
                                LevGameObject[i]->v8c = plr_lastpos = LevGameObject[i]->v80;
                                LevGameObject[i]->respawn_position = LevGameObject[i]->position;
                                LevGameObject[i]->last_safe_position = LevGameObject[i]->respawn_position;
                                LevGameObject[i]->saved_position = LevGameObject[i]->last_safe_position;
                                LevGameObject[i]->velocity = v000;
                                InitSurfaceInfo(LevGameObject[i]);
                                SetObjOnSurface(LevGameObject[i], 0);
                                g_unk009c6ba0[i] = 0.0f;
                            } else {
                                g_unk009c6ba0[i] += FRAMETIME;
                            }
                        }
                    }
                }
            }
        }
    }
}

void FUN_00508ef0(WORLDINFO_s *world) {
    LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "bikeNside_1");
    LevGameObject[1] = GetNamedGameObject(world->aiSys2bf8, "motorbike_2");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "Init_A", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "InArea", NULL);
    if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 1.0f) {
        FUN_00507f00(3);
    } else {
        g_unk009c6ba8[0] = g_unk009c6ba8[1] = 0;
    }
}

void FUN_00508fb0(WORLDINFO_s *world) {
    FUN_00507e30();
    FIND_VEHICLES(world)
}

void FUN_00509020(WORLDINFO_s *world) {
    g_unk009c6ba0[1] = g_unk009c6ba0[0] = 0.0f;
    LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "bikeNside_1");
    LevGameObject[1] = GetNamedGameObject(world->aiSys2bf8, "motorbike_2");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "Init_A", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "InArea", NULL);
    if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 1.0f) {
        FUN_00507f00(4);
    } else {
        g_unk009c6ba8[0] = g_unk009c6ba8[1] = 0;
    }
}

void FUN_005090f0(WORLDINFO_s *world) {
    FIND_VEHICLES(world)
    FUN_00507e30();
    for (i32 i = 0; i < 2; i++) {
        if (LevGameObject[i] != NULL && LevGameObject[i]->p1158 != NULL) {
            g_unk009c6ba0[i] = 0.0f;
        } else if (LevGameObject[i] != NULL && LevGameObject[i]->b24f == 6) {
            if (g_unk009c6ba0[i] > 1.5f) {
                RETURN_TO_SAFE_POSITION(i);
            } else {
                g_unk009c6ba0[i] += FRAMETIME;
            }
        }
    }
}

void FUN_00509330(WORLDINFO_s *world) {
    LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "gondola_1");
    LevBlowUp[0] = GizmoBlowUp_FindByName(world, "Post_chrome1_1");
}

void FUN_00509370(WORLDINFO_s *world) {
    if (LevBlowUp[0] != NULL && !(LevBlowUp[0]->output_flags & 1)) {
        if (LevGameObject[0] != NULL) {
            LevGameObject[0]->position.x = 5.04f;
            LevGameObject[0]->position.y = -0.58f;
            LevGameObject[0]->position.z = 5.06f;
        } else {
            LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "gondola_1");
        }
    }
}

void Unk_005093f0(void) {
}

static BugPitLevel_0064ed50 g_unk009c7710;

void FUN_00509400(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end) {
    g_unk009c7710.FUN_0064ed50(world, buf, end, BUGPITKIND_RAT);
}

void FUN_00509430(WORLDINFO_s *world) {
    g_unk009c7710.FUN_0064f2a0(world);
}

struct GizObstaclePos_00509450 {
    u8 pad0[0x10];
    f32 position[3]; // 0x10
};

void FUN_00509450(WORLDINFO_s *world) {
    LevGizObst[0] = GizObstacle_FindByName(world->giz_obstacle_sys, "S1_A");
    LevGizObst[1] = GizObstacle_FindByName(world->giz_obstacle_sys, "S2_A");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "Sconce1Lit", NULL);
    LevAIMessage[1] = CheckGizAIMessage(gizaimessagesys, "Sconce2Lit", NULL);
}

void FUN_005094d0(WORLDINFO_s *world) {
    if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 1.0f) {
        FUN_0060cd40(((GizObstaclePos_00509450 *)LevGizObst[0])->position, 1.3f);
    }
    if (LevAIMessage[1] != NULL && LevAIMessage[1]->value == 1.0f) {
        FUN_0060cd40(((GizObstaclePos_00509450 *)LevGizObst[1])->position, 1.3f);
    }
    g_unk009c7710.FUN_0064ef90(0, NULL, NULL, world);
}

void FUN_00509570(WORLDINFO_s *world) {
    g_unk009c7710.FUN_0064f120(world);
}

void FUN_00509590(WORLDINFO_s *world) {
    g_unk009c7710.FUN_0064f190(world);
}

void FUN_005095b0(WORLDINFO_s *world) {
    g_unk009c6b54 = AIPathFindLocator(world->aiSys2bf8, "JumpToLoc3");
    g_unk009c6b5c = GetNamedGameObject(world->aiSys2bf8, "KazimBoat2");
    g_unk009c6b58 = (AILOCATOR_s *)AISysFindArea(world->aiSys2bf8, "BoatArea");
    g_unk009c6b60 = GizmoBlowUp_FindByName(world, "spdBoat_1");
    g_unk009c6b64 = CheckGizAIMessage(gizaimessagesys, "BoatSwap", NULL);
}

static nuvec_s g_unk009c873c;

// The locator to jump to and the area around it follow the boat, or the
// wreck once the boats have been swapped.
void FUN_00509640(WORLDINFO_s *world) {
    if (g_unk009c6b54 != NULL && g_unk009c6b5c != NULL && g_unk009c6b58 != NULL && g_unk009c6b64->value == 0.0f) {
        nuvec_s offset;
        g_unk009c6b54->position = *(nuvec_s *)((u8 *)g_unk009c6b5c + 0xbf0);
        g_unk009c6b58->position = *(nuvec_s *)((u8 *)g_unk009c6b5c + 0xbf0);
        NuVecRotateY(&offset, &g_unk009c873c, g_unk009c6b5c->u246);
        NuVecAdd(&g_unk009c6b54->position, &g_unk009c6b54->position, &offset);
        NuVecAdd(&g_unk009c6b58->position, &g_unk009c6b58->position, &offset);
        g_unk009c6b54->position.y += 0.3f;
        g_unk009c6b54->path_info = *(AIPATHINFO *)&g_unk009c6b5c->path;
    }
    if (g_unk009c6b60 != NULL && gizaimessagesys != NULL && g_unk009c6b64->value != 0.0f && g_unk009c6b5c != NULL) {
        nuvec_s *position = &g_unk009c6b60->position;
        *position = *(nuvec_s *)((u8 *)g_unk009c6b5c + 0xbf0);
        *(u16 *)((u8 *)g_unk009c6b60 + 0xf6) = g_unk009c6b5c->u246 + 0x8000;
        GizmoBlowupUpdateMatrix(g_unk009c6b60);
        g_unk009c6b54->position = *position;
        g_unk009c6b58->position = *position;
        *(u16 *)((u8 *)g_unk009c6b58 + 0x28) = *(u16 *)((u8 *)g_unk009c6b60 + 0xf6);
        g_unk009c6b54->position.y += 0.3f;
    }
}

// Colonel Vogel climbs in and out of the tank: 0 inside, 1 outside, 2 getting
// in, 3 getting out.
static i32 g_unk009c6b1c;
static f32 g_unk009c6b50;

void FUN_00509850(WORLDINFO_s *world) {
    LevGameObject[0] = GetNamedGameObject(world->aiSys2bf8, "colonelvogel_1");
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "inside", NULL);
    if (LevGameObject[0] != NULL) {
        LevGameObject[0]->f98c = 0.0f;
    }
    g_unk009c6b50 = 0.0f;
    g_unk009c6b1c = 1;
}

void FUN_005098c0(WORLDINFO_s *world) {
    if (LevGameObject[0] == NULL) {
        return;
    }
    switch (g_unk009c6b1c) {
        case 0:
            if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 0.0f) {
                g_unk009c6b1c = 3;
                i32 action = ActionFromName("GetOutTank");
                ResetAnimPacket((ANIMPACKET_s *)LevGameObject[0]->anim_packet, action);
                LevGameObject[0]->b9db = 0x73;
                LevGameObject[0]->s9d0 = action;
                LevGameObject[0]->f98c = AnimDuration(LevGameObject[0]->type15b0, action, 0.0f, 0.0f, 1);
            }
            break;
        case 1:
            if (g_unk009c6b50 > 0.0f && LevGameObject[0]->b9db < 0) {
                g_unk009c6b50 = AnimDuration(LevGameObject[0]->type15b0, 0x16, 0.0f, 0.0f, 1);
            }
            if (g_unk009c6b50 > 0.0f) {
                g_unk009c6b50 -= FRAMETIME;
                if (g_unk009c6b50 < 0.0f) {
                    g_unk009c6b50 = 0.0f;
                }
            } else {
                if (LevGameObject[0]->b9db != 0xa && LevGameObject[0]->f98c <= 0.0f) {
                    LevGameObject[0]->b9db = 0x73;
                    LevGameObject[0]->s9d0 = 1;
                    ResetAnimPacket((ANIMPACKET_s *)LevGameObject[0]->anim_packet, 1);
                    LevGameObject[0]->f98c = AnimDuration(LevGameObject[0]->type15b0, 1, 0.0f, 0.0f, 1);
                }
                if (LevAIMessage[0] != NULL && LevAIMessage[0]->value == 1.0f) {
                    g_unk009c6b1c = 2;
                    i32 action = ActionFromName("GetInTank");
                    ResetAnimPacket((ANIMPACKET_s *)LevGameObject[0]->anim_packet, action);
                    LevGameObject[0]->b9db = 0x73;
                    LevGameObject[0]->s9d0 = action;
                    LevGameObject[0]->f98c = AnimDuration(LevGameObject[0]->type15b0, action, 0.0f, 0.0f, 1);
                }
            }
            break;
        case 2:
            LevGameObject[0]->b9db = 0x73;
            LevGameObject[0]->f98c -= FRAMETIME;
            if (LevGameObject[0]->f98c <= 0.0f) {
                g_unk009c6b1c = 0;
                LevGameObject[0]->b9db = -1;
            }
            break;
        case 3:
            LevGameObject[0]->b9db = 0x73;
            LevGameObject[0]->f98c -= FRAMETIME;
            if (LevGameObject[0]->f98c <= 0.0f) {
                g_unk009c6b1c = 1;
                LevGameObject[0]->b9db = -1;
            }
            break;
    }
}

struct TruckObstacle_00509be0 {
    u8 pad0[0x34];
    GAMEANIMSET_s *set; // 0x34
    u8 pad38[0xc4 - 0x38];
    u32 flags; // 0xc4
};

struct Unk63c4d0Vec;

struct NUINSTANIM_00509ff0 {
    u8 pad0[0x4c];
    f32 ltime; // 0x4c
};

void FUN_0063c4b0(void);
void Unk_0063c4d0(TruckObstacle_00509be0 *key, TruckObstacle_00509be0 *other, const char *name, const char *a0, const char *a1,
                  const char *a2, Unk63c4d0Vec *off, i16 w, f32 range, u8 b);
NUINSTANIM_00509ff0 *NuSpecialGetInstAnim(nuhspecial_s *sp);
extern "C" void EvalAnim(nuhspecial_s *sp, f32 time, numtx_s *out, i32 a);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);
extern "C" i32 obstacle_gizmotype_id;
extern "C" GameObject_s *Obj;
extern i16 g_unk00908a24;
extern i32 g_unk00933d0c;
extern i32 g_unk00933c40;

struct Unk63c4d0Vec {
    f32 x, y, z;
};

// A truck's passenger place, as gameapi/unk_0063c4b0.cpp keeps it.
struct Unk663db0Entry { // size 0x38
    u8 pad0[8];
    GameObject_s *passenger; // 0x08
    u8 padc[0x38 - 0xc];
};

extern Unk663db0Entry lbl_00ad2da8[4];

// The three trucks that bring soldiers, and Colonel Vogel in the tank.
struct TruckLevel_00509be0 {
    Unk663db0Entry *entries[3];          // 0x00
    TruckObstacle_00509be0 *approach[3]; // 0x0c
    TruckObstacle_00509be0 *loop[3];     // 0x18
    GameObject_s *soldiers[3][2];        // 0x24
    nuhspecial_s trucks[3];              // 0x3c
    i32 pad60;
    i32 get_in_action;   // 0x64
    i32 get_out_action;  // 0x68
    i16 vogel_state;     // 0x6c
    GameObject_s *vogel; // 0x70
    i16 vogel_on;        // 0x74
    f32 time;            // 0x78
};

TruckLevel_00509be0 g_unk009c6aa0;
static GIZAIMESSAGE_s *g_unk009c6a8c;
static GIZAIMESSAGE_s *g_unk009c6a90;
GIZAIMESSAGE_s *g_unk009c6b28;
static GIZAIMESSAGE_s *g_unk009c6b4c;
GIZAIMESSAGE_s *g_unk009c6b68;
static Unk63c4d0Vec g_unk009c6b6c;
// Where a truck's two soldiers sit.
static nuvec_s g_unk009c6b78[2];

void FUN_00509be0(WORLDINFO_s *world) {
    FUN_0063c4b0();
    memset(&g_unk009c6aa0, 0, sizeof(g_unk009c6aa0));
    g_unk009c6aa0.approach[0] = (TruckObstacle_00509be0 *)GizObstacle_FindByName(world->giz_obstacle_sys, "TRCK_L_APPROACH");
    g_unk009c6aa0.approach[1] = (TruckObstacle_00509be0 *)GizObstacle_FindByName(world->giz_obstacle_sys, "TRCK_RGHT_APPRO");
    g_unk009c6aa0.approach[2] = (TruckObstacle_00509be0 *)GizObstacle_FindByName(world->giz_obstacle_sys, "TRCK_FRNT_APPRO");
    g_unk009c6aa0.loop[0] = (TruckObstacle_00509be0 *)GizObstacle_FindByName(world->giz_obstacle_sys, "TRCK_L_LOOP");
    g_unk009c6aa0.loop[1] = (TruckObstacle_00509be0 *)GizObstacle_FindByName(world->giz_obstacle_sys, "TRCK_RGHT_LOOP");
    g_unk009c6aa0.loop[2] = (TruckObstacle_00509be0 *)GizObstacle_FindByName(world->giz_obstacle_sys, "TRCK_FRNT_LOOP");
    g_unk009c6b6c.x = 0.05f;
    g_unk009c6b6c.y = 0.34f;
    g_unk009c6b6c.z = -0.1f;
    Unk_0063c4d0(g_unk009c6aa0.approach[0], NULL, "", "smalltruck_idle", "", "smalltruck_getout", &g_unk009c6b6c, -0x8000, 0.36f, 1);
    Unk_0063c4d0(g_unk009c6aa0.approach[1], NULL, "", "smalltruck_idle", "", "smalltruck_getout", &g_unk009c6b6c, 0x4000, 0.36f, 1);
    Unk_0063c4d0(g_unk009c6aa0.approach[2], NULL, "", "smalltruck_idle", "", "smalltruck_getout", &g_unk009c6b6c, -0x8000, 0.36f, 1);
    g_unk009c6aa0.entries[0] = &lbl_00ad2da8[0];
    g_unk009c6aa0.entries[1] = &lbl_00ad2da8[1];
    g_unk009c6aa0.entries[2] = &lbl_00ad2da8[2];
    g_unk009c6aa0.get_in_action = ActionFromName("getintank");
    g_unk009c6aa0.get_out_action = ActionFromName("getouttank");
    g_unk009c6aa0.vogel_state = 0;
    g_unk009c6aa0.vogel = GetNamedGameObject(world->aiSys2bf8, "Colonel_Vogel");
    if (g_unk009c6aa0.vogel != NULL) {
        g_unk009c6aa0.vogel->flags1418 |= 0x4000;
    }
    g_unk009c6b4c = CheckGizAIMessage(gizaimessagesys, "Truck_Left_Done", NULL);
    g_unk009c6a8c = CheckGizAIMessage(gizaimessagesys, "Truck_Right_Done", NULL);
    g_unk009c6a90 = CheckGizAIMessage(gizaimessagesys, "Truck_Front_Done", NULL);
    g_unk009c6b28 = CheckGizAIMessage(gizaimessagesys, "Vogel_On", NULL);
    g_unk009c6b68 = CheckGizAIMessage(gizaimessagesys, "Vogel_Done", NULL);
    NuSpecialFind(world->scn140, &g_unk009c6aa0.trucks[0], "truck_left", 0);
    NuSpecialFind(world->scn140, &g_unk009c6aa0.trucks[1], "truck_right", 0);
    NuSpecialFind(world->scn140, &g_unk009c6aa0.trucks[2], "truck_front", 0);
    g_unk009c6b78[0] = v000;
    g_unk009c6b78[0].y = v000.y + 0.28f;
    g_unk009c6b78[1] = v000;
    g_unk009c6b78[1].y = v000.y + 0.28f;
    g_unk009c6b78[0].x -= 0.35f;
    g_unk009c6b78[1].x -= 0.5;
    g_unk009c6aa0.vogel_on = 0;
    g_unk0099d6fc[0] = -3.0f;
    g_unk0099d6fc[1] = 0.8f;
}

#define FACE_TANK(OBJECT)                                                                                                                  \
    (OBJECT)->u246 = 0x4000;                                                                                                               \
    (OBJECT)->yaw58 = 0x4000;                                                                                                              \
    (OBJECT)->facing_angle = 0x4000;                                                                                                       \
    (OBJECT)->velocity = v000

void FUN_00509ff0(WORLDINFO_s *world) {
    i32 i;
    i32 j;
    if (g_unk009c6b28 != NULL) {
        if (g_unk009c6b28->value == 1.0f) {
            if (g_unk009c6aa0.vogel_on == 0) {
                for (i = 0; i < 3; i++) {
                    g_unk009c6aa0.soldiers[i][0] = g_unk009c6aa0.soldiers[i][1] = NULL;
                }
                g_unk009c6aa0.vogel_on = 1;
            }
        } else {
            g_unk009c6aa0.vogel_on = 0;
        }
    }
    GameObject_s *object = Obj;
    for (i = 0; i < 64; i++, object = (GameObject_s *)((u8 *)object + 0x15b0)) {
        if (object != NULL && (object->flags1fc & 1) && (object->flags1fc & 0x1000) && ((u8 *)object)[0x257] == 0 &&
            object->type15b0 == g_unk00908a24 && ((u8 *)object)[0x344] > 0 && object->b9db != g_unk00933d0c) {
            u32 truck = ((u8 *)object)[0x344] - 1;
            if (truck < 3) {
                for (j = 0; j < 2; j++) {
                    if (g_unk009c6aa0.soldiers[truck][j] == object) {
                        break;
                    }
                    if (g_unk009c6aa0.soldiers[truck][j] == NULL) {
                        g_unk009c6aa0.soldiers[truck][j] = object;
                        object->flags1418 |= 0x4000;
                        g_unk009c6aa0.time = 0.0f;
                        break;
                    }
                }
            }
        }
    }
    GameObject_s *vogel = g_unk009c6aa0.vogel;
    switch (g_unk009c6aa0.vogel_state) {
        case 0:
            if (g_unk009c6b28 != NULL && g_unk009c6b28->value == 1.0f) {
                g_unk009c6aa0.vogel_state = 1;
                ResetAnimPacket((ANIMPACKET_s *)vogel->anim_packet, g_unk009c6aa0.get_out_action);
                vogel->b9db = g_unk00933c40;
                vogel->s9d0 = g_unk009c6aa0.get_out_action;
                vogel->f98c = AnimDuration(vogel->type15b0, g_unk009c6aa0.get_out_action, 0.0f, 0.0f, 1);
                vogel->facing_angle = vogel->yaw58 = vogel->u246 = 0x4000;
                vogel->flags1418 |= 0x4000;
                vogel->velocity = v000;
            }
            break;
        case 1:
            vogel->b9db = g_unk00933c40;
            vogel->f98c -= FRAMETIME;
            FACE_TANK(vogel);
            vogel->flags1418 |= 0x4000;
            if (vogel->f98c <= 0.0f) {
                g_unk009c6aa0.vogel_state = 2;
                ResetAnimPacket((ANIMPACKET_s *)vogel->anim_packet, -1);
                vogel->f98c = 0.0f;
                vogel->flags1418 &= ~0x4000;
                vogel->b9db = -1;
            }
            break;
        case 2:
            if (g_unk009c6b68 != NULL && g_unk009c6b68->value >= 1.0f) {
                vogel->flags1418 |= 0x4000;
                if (g_unk009c6b68->value == 2.0f) {
                    g_unk009c6aa0.vogel_state = 3;
                    ResetAnimPacket((ANIMPACKET_s *)vogel->anim_packet, g_unk009c6aa0.get_in_action);
                    vogel->b9db = g_unk00933c40;
                    vogel->s9d0 = g_unk009c6aa0.get_in_action;
                    vogel->f98c = AnimDuration(vogel->type15b0, g_unk009c6aa0.get_in_action, 0.0f, 0.0f, 1);
                    vogel->u246 = vogel->yaw58 = vogel->facing_angle = 0x4000;
                    vogel->velocity = v000;
                }
            }
            break;
        case 3:
            vogel->b9db = g_unk00933c40;
            vogel->f98c -= FRAMETIME;
            FACE_TANK(vogel);
            vogel->flags1418 |= 0x4000;
            if (vogel->f98c <= 0.0f) {
                ResetAnimPacket((ANIMPACKET_s *)vogel->anim_packet, -1);
                vogel->f98c = 0.0f;
                vogel->b9db = -1;
                g_unk009c6aa0.vogel_state = 0;
                AILOCATOR_s *locator = AIPathFindLocator(world->aiSys2bf8, "VOGEL");
                if (locator != NULL) {
                    vogel->position = locator->position;
                    TURN_TO_LOCATOR(vogel, locator);
                    vogel->saved_position = vogel->last_safe_position = vogel->respawn_position = vogel->v8c = vogel->v80 = vogel->v98 =
                        vogel->position;
                    InitSurfaceInfo(vogel);
                }
            }
            break;
    }
    g_unk009c6aa0.time += FRAMETIME;
    for (i = 0; i < 3; i++) {
        TruckObstacle_00509be0 *obstacle = g_unk009c6aa0.approach[i];
        if (obstacle != NULL && (obstacle->flags & 1) && (obstacle->flags & 2) && (obstacle->set->flags_low & 1)) {
            nuhspecial_s *truck = &g_unk009c6aa0.trucks[i];
            if (truck != NULL) {
                numtx_s matrix;
                EvalAnim(truck, NuSpecialGetInstAnim(truck)->ltime, &matrix, 1);
                for (j = 0; j < 2; j++) {
                    GameObject_s *soldier = g_unk009c6aa0.soldiers[i][j];
                    if (soldier != NULL && (soldier->flags1fc & 1) && (soldier->flags1fc & 0x1000) && ((u8 *)soldier)[0x257] == 0) {
                        if (g_unk009c6aa0.time > 0.8f) {
                            soldier->flags1418 &= ~0x4000;
                        }
                        soldier->position = *(nuvec_s *)&matrix.m30;
                        NuVecAdd(&soldier->position, &soldier->position, &g_unk009c6b78[j]);
                        *(numtx_s *)((u8 *)soldier + 0x1080) = matrix;
                        soldier->saved_position = soldier->last_safe_position = soldier->respawn_position = soldier->v8c = soldier->v80 =
                            soldier->v98 = *(nuvec_s *)((u8 *)soldier + 0x10b0) = soldier->position;
                        soldier->velocity = v000;
                        *(nuvec_s *)((u8 *)soldier + 0x1c0) = *(nuvec_s *)((u8 *)soldier + 0x3dc) = soldier->position;
                        ((u8 *)soldier)[0x151e] = 5;
                        AILOCATOR_s *locator;
                        if (i == 0) {
                            locator = AIPathFindLocator(world->aiSys2bf8, "Locator_1");
                        } else if (i == 1) {
                            locator = AIPathFindLocator(world->aiSys2bf8, "Locator_2");
                        } else {
                            locator = AIPathFindLocator(world->aiSys2bf8, "Locator_3");
                        }
                        if (locator != NULL) {
                            *(AIPATHINFO *)&soldier->path = locator->path_info;
                            InitSurfaceInfo(soldier);
                            SetObjOnSurface(soldier, 0);
                        }
                    }
                }
            }
        } else {
            GIZMO_s *gizmo = GizmoFindByData(WORLD->gizmoSys2b0c, obstacle_gizmotype_id, g_unk009c6aa0.loop[i]);
            if (gizmo != NULL && GizmoGetOutput(WORLD->gizmoSys2b0c, gizmo, 1, 1)) {
                GameObject_s *passenger = g_unk009c6aa0.entries[i]->passenger;
                if (passenger != NULL) {
                    ((u8 *)passenger)[0x9c3] = 3;
                }
            }
        }
    }
}

void FUN_0050a940(WORLDINFO_s *world) {
    for (i32 i = 0; i < g_unk00aae218; i++) {
        GameObject_s *object = Player[i];
        if (object != NULL && (object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
            object->flags140c &= ~0x100000;
            if (!(object->flags1fc & 0x80) && object->v80.x > -3.0f && object->v80.x < 0.0f && object->v80.y > 0.0f &&
                object->v80.z > 13.0 && object->v80.z < 15.0) {
                object->flags140c |= 0x100000;
            }
        }
    }
}

static BugPitLevel_0064ed50 g_unk009c7cc0;

void FUN_0050aa40(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end) {
    g_unk009c7cc0.FUN_0064ed50(world, buf, end, BUGPITKIND_SNAKE);
}

void FUN_0050aa70(WORLDINFO_s *world) {
    g_unk009c7cc0.FUN_0064f2a0(world);
    LevAIMessage[0] = CheckGizAIMessage(gizaimessagesys, "TrialsC_LitFire", NULL);
}

void FUN_0050aab0(WORLDINFO_s *world) {
    if (LevAIMessage[0] != NULL && LevAIMessage[0]->value > 0.0f) {
        nuvec_s fire;
        fire.x = -10.367f;
        fire.y = 0.0f;
        fire.z = 25.754f;
        FUN_0060cd40(&fire.x, 1.85f);
    }
    g_unk009c7cc0.FUN_0064ef90(0, NULL, NULL, world);
}

void FUN_0050ab30(WORLDINFO_s *world) {
    g_unk009c7cc0.FUN_0064f120(world);
}

void FUN_0050ab50(WORLDINFO_s *world) {
    g_unk009c7cc0.FUN_0064f190(world);
}

static BugPitLevel_0064ed50 g_unk009c6bb0;

void FUN_0050ab70(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end) {
    g_unk009c6bb0.FUN_0064ed50(world, buf, end, BUGPITKIND_SNAKE);
}

void FUN_0050aba0(WORLDINFO_s *world) {
    g_unk009c6bb0.FUN_0064f2a0(world);
}

void FUN_0050abc0(WORLDINFO_s *world) {
    g_unk009c6bb0.FUN_0064ef90(0, NULL, NULL, world);
}

void FUN_0050abe0(WORLDINFO_s *world) {
    g_unk009c6bb0.FUN_0064f120(world);
}

void FUN_0050ac00(WORLDINFO_s *world) {
    g_unk009c6bb0.FUN_0064f190(world);
}

void FUN_0050ac20(WORLDINFO_s *world) {
    g_unk0099d6fc[0] = 2.5f;
    g_unk0099d6fc[1] = 0.8f;
}

static BugPitLevel_0064ed50 g_unk009c7160;

void FUN_0050ac40(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end) {
    g_unk009c7160.FUN_0064ed50(world, buf, end, BUGPITKIND_SNAKE);
}

void FUN_0050ac70(WORLDINFO_s *world) {
    g_unk009c7160.FUN_0064f2a0(world);
}

void FUN_0050ac90(WORLDINFO_s *world) {
    g_unk009c7160.FUN_0064ef90(0, NULL, NULL, world);
}

void FUN_0050acb0(WORLDINFO_s *world) {
    g_unk009c7160.FUN_0064f120(world);
}

void FUN_0050acd0(WORLDINFO_s *world) {
    g_unk009c7160.FUN_0064f190(world);
}
