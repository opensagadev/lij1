// legogame/gizactions_0047ec70.cpp: ported from saga-pc.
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
extern "C" i32 turret_gizmotype_id;

extern "C" void GizActions_PlaySpecial(GIZFLOW *flow, FLOWBOX *unused, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    i32 forward = 1;
    i32 snap = 0;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "Name");
        if (value != NULL) {
            name = value + NuStrLen("Name") + 1;
        } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
            forward = 0;
        } else if (NuStrICmp(params[i], "FORWARD") == 0) {
            forward = 1;
        } else if (NuStrICmp(params[i], "SNAP") == 0) {
            snap = 1;
        }
    }
    if (name != NULL) {
        GIZMO *gizmo = GizmoFindByName((GIZMOSYS *)flow->gizmo_sys, gizspecial_gizmotype_id, name);
        if (gizmo != NULL) {
            GIZSPECIAL_s *special = (GIZSPECIAL_s *)gizmo->object;
            if (special != NULL) {
                if (forward != 0) {
                    if (snap != 0) {
                        GameAnimSet_JumpToEnd(special->anim_set);
                    } else {
                        GameAnimSet_Play(special->anim_set, 1.0f, 0);
                    }
                } else if (snap != 0) {
                    GameAnimSet_JumpToStart(special->anim_set);
                } else {
                    GameAnimSet_Play(special->anim_set, -1.0f, 0);
                }
            }
        }
    }
}

extern "C" void GizActions_PlayForce(GIZFLOW *flow, FLOWBOX *unused, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    i32 forward = 1;
    i32 snap = 0;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "Name");
        if (value != NULL) {
            name = value + NuStrLen("Name") + 1;
        } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
            forward = 0;
        } else if (NuStrICmp(params[i], "FORWARD") == 0) {
            forward = 1;
        } else if (NuStrICmp(params[i], "SNAP") == 0) {
            snap = 1;
        }
    }
    if (name != NULL) {
        GIZMO *gizmo = GizmoFindByName((GIZMOSYS *)flow->gizmo_sys, force_gizmotype_id, name);
        if (gizmo != NULL) {
            GIZFORCE *force;
            force = (GIZFORCE *)gizmo->object;
            if (force != NULL) {
                if (forward != 0) {
                    if (snap != 0) {
                        force->runtime_flags |= GIZFORCE_COMPLETION_PENDING;
                        GameAnimSet_JumpToEnd(force->anim_set);
                    } else {
                        GizForce_PlayForwards(force);
                    }
                } else if (snap != 0) {
                    GameAnimSet_JumpToStart(force->anim_set);
                } else {
                    GizForce_PlayBackwards(force);
                }
            }
        }
    }
}

extern "C" void GizActions_PlayRadio(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    char *special_name;
    char *blowup_name;
    i32 play;
    i32 index;
    special_name = NULL;
    play = 1;
    blowup_name = NULL;
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "BlowUp=");
        if (value != NULL) {
            blowup_name = value + NuStrLen("BlowUp=");
        } else if ((value = NuStrIStr(params[index], "Special=")) != NULL) {
            special_name = value + NuStrLen("Special=");
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            play = 0;
        }
    }
    if (special_name != NULL || blowup_name != NULL) {
        PlayRadio(special_name, blowup_name, play);
    }
}

extern "C" void GizActions_PlayCutscene(GIZFLOW *unused0, FLOWBOX *unused1, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            name = value + NuStrLen("name=");
        }
    }
    NewCutScene(NULL, WorldInfo_CurrentlyActive()->cutscene_sys, name, 0);
}

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);

struct GIZFLOW_s {          // size 0x10
    GIZMOSYS_s *gizmo_sys;  // 0x0
    i32 flowbox_count;      // 0x4
    FLOWBOX *flowboxes;     // 0x8
    u8 frame;               // 0xc
    u8 pointers_need_reset; // 0xd
};
struct FLOWBOX_s;
struct CUTINFO_s;
CUTINFO_s *CutScene_Find(CUTSYS *system, char *name);
struct CutsceneHolder_unk;
void FUN_005fd5d0(CutsceneHolder_unk *h);

// from lb1 legogame/unk_00481b80.cpp
void GizActions_StopCutscene(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != 0) {
            name = value + NuStrLen("name=");
        }
    }
    if (name != 0) {
        CUTINFO_s *cutscene = CutScene_Find((CUTSYS *)WORLD->cutscene_sys, name);
        if (cutscene != 0) {
            FUN_005fd5d0((CutsceneHolder_unk *)cutscene);
        }
    }
}

struct GIZMOBLOWUP_s {
    u8 pad0[0x128 - 0x0];
};

GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *wi, char *name);
extern i32 obstacle_gizmotype_id;
extern i32 teleport_gizmotype_id;
i32 SuperCounter_CharCheck(i32 id1, nuvec_s *pos, i32 id3, char *base, char *mask, i32 count);
struct SUPERCOUNTER;
extern SUPERCOUNTER *g_unk00aab334;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;

// from lb1 legogame/unk_00481b80.cpp
void GizActions_SetSuperCounter(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    i32 char_id = -1;
    i32 teleport_index = -1;
    char *char_name = 0;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZMOBLOWUP_s *blowup = 0;
    char *obstacle = 0;
    char *teleport = 0;
    char *out = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "char_name=");
        if (value != 0) {
            char_name = value + NuStrLen("char_name") + 1;
        } else if ((value = NuStrIStr(params[i], "blowup=")) != 0) {
            value += NuStrLen("blowup") + 1;
            blowup = GizmoBlowUp_FindByName(world, value);
        } else if ((value = NuStrIStr(params[i], "obstacle=")) != 0) {
            value += NuStrLen("obstacle") + 1;
            GIZMO *gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                obstacle = (char *)gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "teleport0=")) != 0) {
            value += NuStrLen("teleport0") + 1;
            GIZMO *gizmo = GizmoFindByName(world->gizmo_sys, teleport_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                teleport_index = 1;
                teleport = (char *)gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "teleport1=")) != 0) {
            value += NuStrLen("teleport1") + 1;
            GIZMO *gizmo = GizmoFindByName(world->gizmo_sys, teleport_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                teleport_index = 3;
                teleport = (char *)gizmo->object;
            }
        }
    }
    if (char_name != 0) {
        char_id = CharIDFromName(char_name);
    }
    if (blowup != 0) {
        out = (char *)blowup + 0x58;
    } else if (obstacle != 0) {
        out = obstacle + 0x10;
    } else if (teleport != 0 && teleport_index != -1) {
        out = teleport + 0x40 + teleport_index * 12;
    }
    if (char_id != -1 && out != 0) {
        SuperCounter_CharCheck(char_id, (nuvec_s *)out, WORLD->level_idx, (char *)g_unk00aab334, ((char *)&Game + 0x7f7c), 1);
    }
}

extern "C" void GizActions_HitBlowup(GIZFLOW *unused0, FLOWBOX *unused1, char **params, i32 count) {
    i32 index;
    i8 gizmo_type = 0;
    char *name = NULL;
    i32 damage = 0;
    if (0 >= count) {
        return;
    }
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], (char *)"name=");
        if (value != NULL) {
            name = value + NuStrLen("name=");
        } else if (NuStrICmp(params[index], "BLOWUP") == 0) {
            gizmo_type = 0;
        } else if (NuStrICmp(params[index], "TURRET") == 0) {
            gizmo_type = 1;
        } else if ((value = NuStrIStr(params[index], (char *)"damage=")) != NULL) {
            value += NuStrLen("damage=");
            damage = (i32)NuAToF(value);
        }
    }
    if (name == NULL || damage == 0) {
        return;
    }
    switch (gizmo_type) {
        case 0: {
            GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, name);
            if (gizmo != NULL && gizmo->object != NULL) {
                GizmoBlowupBlowup((GIZMOBLOWUP *)gizmo->object, 1, -1, damage, NULL, 1);
            }
            break;
        }
        case 1: {
            GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, turret_gizmotype_id, name);
            if (gizmo != NULL && gizmo->object != NULL) {
                GizTurrets_Hit(WORLD, (GIZTURRET_s *)gizmo->object, NULL, -1, damage);
            }
            break;
        }
    }
}

void GizActions_ActivateBelt(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    i32 index;
    i8 active = 1;
    for (index = 0; index < count; ++index) {
        if (NuStrICmp(params[index], "FALSE") == 0) {
            active = 0;
        } else if (NuStrICmp(params[index], "TRUE") == 0) {
            active = 1;
        }
    }
    WorldInfo_CurrentlyActive()->belt_active = active;
}

extern "C" void GizActions_EnableSock(GIZFLOW *unused0, FLOWBOX *unused1, char **params, i32 count) {
    i32 i;
    i32 enabled = 1;
    i32 index = -1;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], (char *)"ix=");
        if (value != NULL) {
            index = (i32)NuAToF(value + 3);
        } else {
            value = NuStrIStr(params[i], "name=");
            if (value != NULL) {
                SOCK *sock = FindSock(WORLD->sock_sys, value + 5);
                if (sock != NULL) {
                    index = sock - WORLD->sock_sys->socks;
                }
            } else if (NuStrIStr(params[i], "FALSE") != NULL) {
                enabled = 0;
            }
        }
    }
    if (enabled != 0) {
        SockOn(WORLD->sock_sys, index);
    } else {
        SockOff(WORLD->sock_sys, index);
    }
}

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

void Rail_SetRailSpecial(struct EntryList00632630 *list, i32 index, u32 *pos);
void Rail_SetJump(struct List006326a0 *list, i32 index, i32 on);

// from lb1 legogame/unk_00481b80.cpp
void GizActions_SetRailSpecial(void *flow, void *box, char **params, i32 count) {
    char *name = 0;
    i32 player_id = -1;
    char *world = (char *)WorldInfo_CurrentlyActive();
    char jump = 0;
    nuhspecial_s special;
    for (i32 i = 0; i < count; i++) {
        char *s = NuStrIStr(params[i], "playerid");
        if (s != 0) {
            s += NuStrLen("playerid") + 1;
            player_id = NuAToI(s);
        } else if ((s = NuStrIStr(params[i], "special")) != 0) {
            i32 len = NuStrLen("special");
            name = s + len + 1;
            void *scene = *(void **)(world + 0x140);
            NuSpecialFind((NUGSCN *)scene, &special, name, 0);
        } else if (NuStrICmp(params[i], "jump") == 0) {
            jump = 1;
        }
    }
    if (player_id != -1) {
        if (name != 0) {
            if (NuSpecialExistsFn(&special)) {
                *(f32 *)((char *)NuSpecialGetInstAnim(&special) + 0x4c) = 1.0f;
                Rail_SetRailSpecial((struct EntryList00632630 *)(*(void **)(world + 0x521c)), player_id, (u32 *)&special);
            } else {
                Rail_SetRailSpecial((struct EntryList00632630 *)(*(void **)(world + 0x521c)), player_id, 0);
            }
        }
        Rail_SetJump((struct List006326a0 *)(*(void **)(world + 0x521c)), player_id, jump);
    }
}

extern "C" i32 GetSfxId(const char *name);

// from lb1 legogame/unk_00481b80.cpp
void GizActions_PlaySfxInit(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    char *world = (char *)WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name");
        if (value != 0) {
            name = value + NuStrLen("name") + 1;
        }
    }
    if (name != 0) {
        i32 id = GetSfxId(name);
        if (id != -1) {
            ((u16 *)(world + 0x2aec))[id / 16] |= 1 << (id % 16);
        }
    }
}
