#pragma once
// What the levels' own init and update functions share.
#include "gameapi/bugpitlevel_unk.h"
#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/gameapi/gameanim_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"

struct GIZAIMESSAGESYS_s;
struct GIZOBSTACLE_s;

struct GIZAIMESSAGE_s {
    u8 pad0[0x28];
    f32 value; // 0x28
};

struct AIAreaOwner_s {
    u8 pad0[0x244];
    AIAREA_s *areas; // 0x244
};

struct AILOCATOR_s { // size 0x44
    char name[0x10];
    nuvec_s position; // 0x10
    u16 y_rot;        // 0x1c
    u8 pad1e[0x20 - 0x1e];
    AIPATHINFO path_info; // 0x20
    u8 pad3c[0x44 - 0x3c];
};

// The AI system, down to its two players.
struct LevelAISys {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
    u8 pad228[0x234 - 0x228];
    AILOCATOR_s *locators; // 0x234
    u8 pad238[0x1698 - 0x238];
    GameObject_s *player_1; // 0x1698
    GameObject_s *player_2; // 0x169c
};

struct GIZSPECIAL_s {
    u8 pad0[0x20];
    GAMEANIMSET_s *set; // 0x20
};

// The level's own things, looked up by its init function.
extern "C" GameObject_s *LevGameObject[8];
extern "C" GIZMO_s *LevGizmo[12];
extern "C" GIZAIMESSAGE_s *LevAIMessage[8];
extern "C" nuhspecial_s LevHSpecial[88];
extern AIAREA_s *LevArea[8];
extern GIZMOBLOWUP_s *LevBlowUp[8];
extern GIZOBSTACLE_s *LevGizObst[8];

extern "C" WORLDINFO_s *WORLD;
extern "C" GameObject_s *Player[8];
extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;
extern "C" i32 FreePlay;
extern f32 FRAMETIME;
extern "C" const f64 PlayerRandomScale;
extern "C" GIZAIMESSAGESYS_s *gizaimessagesys;

extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out);
extern "C" AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
extern "C" AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *sys, char *name);
GIZMO_s *createGizSpecial(void *world, char *name);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
extern "C" GIZOBSTACLE_s *GizObstacle_FindByName(void *sys, char *name);
