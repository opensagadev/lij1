// legogame/unk_0047d0d0.cpp: ported from lb1.

#include <new>
#include <string.h>

#include "lb1/nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct GIZACTIONDEFN_s { // size 0xc
    char *name;          // 0x0
    void *action;        // 0x4
    void *load;          // 0x8
};

extern "C" void GizActions_SetVisibility(struct GIZFLOW_s *unused0, struct FLOWBOX_s *unused1, char **params, i32 count);
void GizAction_SetGizmoVisibility(void **, void *, char **, i32);
extern "C" void GizActions_SetPickupVisibility(struct GIZFLOW_s *flow, struct FLOWBOX_s *box, char **params, i32 count);
void GizAction_ActivateGizmo(void **, void *, char **, i32);
void GizAction_ActivateChar(void **, void *, char **, i32);
void GizAction_EnableFlowBox(struct Flow47d540 *, void *, char **, i32);
void GizAction_SetEffectVisibility(void *, void *, char **, i32);
void GizAction_ActivateEffect(void *, void *, char **, i32);
void GizAction_ChangeTechnoTgt(void *, void *, char **, i32);
extern "C" void GizAction_SetAIMessage(struct GIZFLOW_s *unused0, struct FLOWBOX_s *unused1, char **params, i32 count);
extern "C" void GizAction_SetAIState(struct GIZFLOW_s *unused0, struct FLOWBOX_s *unused1, char **params, i32 count);
extern "C" void GizActions_CompleteLevel(struct GIZFLOW_s *unused0, struct FLOWBOX_s *unused1, char **params, i32 count);
void GizActions_GoToNewLevel(struct GIZFLOW_s *, struct FLOWBOX_s *, char **, i32);
void GizActions_GoThroughDoor(struct GIZFLOW_s *, struct FLOWBOX_s *, char **, i32);
void GizActions_PlayObstacle(struct GIZFLOW *, struct FLOWBOX *, char **, i32);
extern "C" void GizActions_PlaySpecial(struct GIZFLOW_s *flow, struct FLOWBOX_s *unused, char **params, i32 count);
extern "C" void GizActions_PlayForce(struct GIZFLOW_s *flow, struct FLOWBOX_s *unused, char **params, i32 count);
extern "C" void GizActions_ChangeObstTriggerType(struct GIZFLOW_s *flow, struct FLOWBOX_s *unused1, char **params, i32 count);
extern "C" void GizActions_PlayRadio(struct GIZFLOW_s *unused0, struct FLOWBOX_s *unused1, char **params, i32 count);
extern "C" void GizActions_PlayCutscene(struct GIZFLOW_s *unused0, struct FLOWBOX_s *unused1, char **params, i32 count);
void GizActions_StopCutscene(struct GIZFLOW_s *, struct FLOWBOX_s *, char **, i32);
extern "C" void GizActions_HitBlowup(struct GIZFLOW_s *unused0, struct FLOWBOX_s *unused1, char **params, i32 count);
void GizActions_ActivateBelt(struct GIZFLOW *, struct FLOWBOX *, char **, i32);
extern "C" void GizActions_EnableSock(struct GIZFLOW_s *unused0, struct FLOWBOX_s *unused1, char **params, i32 count);
void GizActions_ActivateGrabber(struct GIZFLOW *, struct FLOWBOX *, char **, i32);
void GizActions_CanTakeOver(struct GIZFLOW *, struct FLOWBOX *, char **, i32);
void GizActions_SetRailSpecial(void *, void *, char **, i32);
void GizActions_PlaySfx(struct GIZFLOW_s *, struct FLOWBOX_s *, char **, i32);
void GizActions_PlaySfxInit(struct GIZFLOW_s *, struct FLOWBOX_s *, char **, i32);
void GizActions_SetObstacleLooping(struct GIZFLOW_s *, struct FLOWBOX_s *, char **, i32);
void GizActions_PlayOverlay(struct GIZFLOW_s *, struct FLOWBOX_s *, char **, i32);
void GizActions_SetSuperCounter(struct GIZFLOW_s *, struct FLOWBOX_s *, char **, i32);

GIZACTIONDEFN_s g_gizActionDefs[32] = {{"SetVisibility", (void *)GizActions_SetVisibility},
                                       {"SetGizmoVisibility", (void *)GizAction_SetGizmoVisibility},
                                       {"SetPickupVisibility", (void *)GizActions_SetPickupVisibility},
                                       {"ActivateGizmo", (void *)GizAction_ActivateGizmo},
                                       {"ActivateChar", (void *)GizAction_ActivateChar},
                                       {"TurnOnFlowBox", (void *)GizAction_EnableFlowBox},
                                       {"ActivateEffect", (void *)GizAction_SetEffectVisibility},
                                       {"ActivatePartEffect", (void *)GizAction_ActivateEffect},
                                       {"ChangeTechnoTarget", (void *)GizAction_ChangeTechnoTgt},
                                       {"SetAIMessage", (void *)GizAction_SetAIMessage},
                                       {"SetAIState", (void *)GizAction_SetAIState},
                                       {"CompleteLevel", (void *)GizActions_CompleteLevel},
                                       {"GoToNewLevel", (void *)GizActions_GoToNewLevel},
                                       {"GoThroughDoor", (void *)GizActions_GoThroughDoor},
                                       {"PlayObstacle", (void *)GizActions_PlayObstacle},
                                       {"PlaySpecial", (void *)GizActions_PlaySpecial},
                                       {"PlayForce", (void *)GizActions_PlayForce},
                                       {"ChangeObstTriggerType", (void *)GizActions_ChangeObstTriggerType},
                                       {"PlayRadio", (void *)GizActions_PlayRadio},
                                       {"PlayCutscene", (void *)GizActions_PlayCutscene},
                                       {"StopCutscene", (void *)GizActions_StopCutscene},
                                       {"HitBlowup", (void *)GizActions_HitBlowup},
                                       {"ActivateBelt", (void *)GizActions_ActivateBelt},
                                       {"EnableSock", (void *)GizActions_EnableSock},
                                       {"ActivateGrabber", (void *)GizActions_ActivateGrabber},
                                       {"canTakeOver", (void *)GizActions_CanTakeOver},
                                       {"SetRailSpecial", (void *)GizActions_SetRailSpecial},
                                       {"PlaySfx", (void *)GizActions_PlaySfx, (void *)GizActions_PlaySfxInit},
                                       {"SetObstacleLooping", (void *)GizActions_SetObstacleLooping},
                                       {"PlayOverlay", (void *)GizActions_PlayOverlay},
                                       {"SetSuperCounter", (void *)GizActions_SetSuperCounter},
                                       {0}};

struct UnkBitWorld;

i32 Unk_SetWorldFlagBit(UnkBitWorld *world, u32 index, i32 clear);

extern "C" char *WorldInfo_CurrentlyActive(void);
extern u8 debris_object_switches[0x80];

void SetEffectVisibility(char *name, i32 visible);
struct Unk4a7630Progress;
i32 FUN_004a9130(Unk4a7630Progress *progress, char *name, i32 visible);

struct Unk0047d010World {
    u8 pad000[0x134];
    Unk4a7630Progress *effects; // 0x134
};

void GizAction_SetEffectVisibility(void *flow, void *box, char **params, i32 count) {
    i32 visible = 1;
    char *name = NULL;
    for (i32 i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "effect");
        if (value != NULL) {
            name = value + NuStrLen("effect") + 1;
        } else if (NuStrICmp(params[i], "FALSE") == 0) {
            visible = 0;
        }
    }
    if (name != NULL) {
        SetEffectVisibility(name, visible);
        FUN_004a9130(((Unk0047d010World *)WorldInfo_CurrentlyActive())->effects, name, visible);
    }
}

void GizAction_ActivateEffect(void *flow, void *box, char **params, i32 count) {
    i32 visible = 1;
    i32 id = -1;
    for (i32 i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "part_effect_id");
        if (value != NULL) {
            value += NuStrLen("part_effect_id") + 1;
            id = NuAToI(value);
            if (id < 0 || id >= 0x80) {
                id = -1;
            }
        } else if (NuStrICmp(params[i], "FALSE") == 0) {
            visible = 0;
        }
    }
    if (id != -1) {
        debris_object_switches[id] = visible;
        Unk_SetWorldFlagBit(*(UnkBitWorld **)(WorldInfo_CurrentlyActive() + 0x134), id, visible);
    }
}
