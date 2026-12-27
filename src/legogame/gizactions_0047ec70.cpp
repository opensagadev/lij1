// legogame/gizactions_0047ec70.cpp: ported from saga-pc (tools/mapping/port.py).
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
