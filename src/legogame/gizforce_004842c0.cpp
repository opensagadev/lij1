// legogame/gizforce_004842c0.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "legogame/gamestatus.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/gizmo/object/giztorpedo.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/gizbombgen.h"
#include "legoapi/gizmos/trigger/gizrandom.h"
#include "legoapi/gizmos/trigger/giztimer.h"
#include "legoapi/props/doors/doors.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/gizmos/traps/gizturret.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmos/fx/guidelines.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/tightrope.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

static GIZFORCE *FindForceForSfx(WORLDINFO *world, char *name) {
    GIZFORCESYS *system = world->giz_force_sys;
    GIZFORCE *force;
    i32 i;
    if (system != NULL) {
        force = system->forces;
        for (i = 0; i < system->count; ++i, ++force) {
            GAMEANIMOBJ *object;
            if (force->anim_set == NULL) {
                continue;
            }
            for (object = force->anim_set->objects; object != NULL; object = object->next) {
                char *special_name = NuSpecialGetName(&object->special);
                if (special_name != NULL && NuStrICmp(name, special_name) == 0) {
                    return force;
                }
            }
        }
    }
    return NULL;
}

static GIZFORCE *GizForceSFX_force = 0;
static WORLDINFO *GizForceSFX_worldinfo = 0;

struct Unk00484090Obj {
    u8 pad0[0xb74 - 0x0];
    void *fb90;
};

// from lb1 gameapi/gizdig_unk.cpp
void Unk_00484090(Unk00484090Obj *obj) {
    if (obj->fb90) {
        memset(obj->fb90, 0, 0x630);
    }
}

static void GizForceSFX_forcename(NUFPAR *parser) {
    GizForceSFX_force = NULL;
    if (NuFParGetWord(parser) != 0) {
        GizForceSFX_force = FindForceForSfx(GizForceSFX_worldinfo, parser->word_buffer_ptr);
    }
}

static void GizForceSFX_processsfx(NUFPAR *parser) {
    if (GizForceSFX_force != NULL && NuFParGetWord(parser) != 0 && GizForceSFX_force->process_sfx == -1) {
        GizForceSFX_force->process_sfx = (i16)GetSfxId(parser->word_buffer_ptr);
    }
}

static void GizForceSFX_completesfx(NUFPAR *parser) {
    if (GizForceSFX_force != NULL && NuFParGetWord(parser) != 0 && GizForceSFX_force->complete_sfx == -1) {
        GizForceSFX_force->complete_sfx = (i16)GetSfxId(parser->word_buffer_ptr);
    }
}

static void GizForceSFX_returnsfx(NUFPAR *parser) {
    if (GizForceSFX_force != NULL && NuFParGetWord(parser) != 0 && GizForceSFX_force->return_sfx == -1) {
        GizForceSFX_force->return_sfx = (i16)GetSfxId(parser->word_buffer_ptr);
    }
}

static i32 GizForceSFX_load_version = 99999;
static NUFPCOMJMP GizForceSFX_ConfigKeywords[] = {{"forcename", GizForceSFX_forcename},
                                                  {"processsfx", GizForceSFX_processsfx},
                                                  {"completesfx", GizForceSFX_completesfx},
                                                  {"returnsfx", GizForceSFX_returnsfx},
                                                  {NULL, NULL}};

void GizForceSFX_Configure(WORLDINFO *world, char *config) {
    NUFPAR *parser;
    i32 inside;
    if (GizForceSFX_load_version >= 16 || world == NULL || world->giz_force_sys == NULL || world->giz_force_sys->count == 0) {
        return;
    }
    GizForceSFX_force = NULL;
    GizForceSFX_worldinfo = world;
    parser = NuFParCreateMem("ForceSFX", config, 0xffff);
    if (parser == NULL) {
        return;
    }
    NuFParPushCom(parser, GizForceSFX_ConfigKeywords);
    inside = 0;
    while (NuFParGetLine(parser) != 0) {
        while (NuFParGetWord(parser) != 0) {
            if (inside) {
                if (NuStrICmp(parser->word_buffer_ptr, "forcesfx_end") == 0) {
                    inside = 0;
                } else {
                    NuFParInterpretWord(parser);
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "forcesfx_start") == 0) {
                inside = 1;
            }
        }
    }
    NuFParPopCom(parser);
    NuFParDestroy(parser);
}
