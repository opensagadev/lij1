// legogame/gizforce.cpp: ported from saga-pc.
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

extern "C" void GizForces_Draw(void *world_pointer, void *system_pointer, f32 unused) {
    WORLDINFO *world = (WORLDINFO *)world_pointer;
    GIZFORCESYS *system = (GIZFORCESYS *)system_pointer;
    GIZFORCE *force;
    GAMEANIMOBJ *object;
    NUMTX *draw_matrix;
    NUMTX reflection;
    f32 reflection_height;
    i32 index;
    if (system == NULL) {
        return;
    }
    force = system->forces;
    for (index = 0; index < system->count; ++index, ++force) {
        if (!(force->runtime_flags & GIZFORCE_VISIBLE) || !(force->runtime_flags & GIZFORCE_ON_SCREEN) ||
            (force->room_id >= 0 && world->rooms_visible_ptr[force->room_id] == 0)) {
            continue;
        }
        ResetShadowMapRendering();
        if (force->config_flags & GIZFORCE_CONFIG_REFLECTION) {
            GameAnimSet_DrawReflection(force->anim_set, 2, force->vertical_range, NULL);
        }
        if (!(force->config_flags & GIZFORCE_CONFIG_SHADOW)) {
            EnableShadowMapRendering(0);
        }
        if (!(force->config_flags & GIZFORCE_CONFIG_BASE_SOCKET) || !(force->runtime_flags & GIZFORCE_SOCKET_HIDDEN)) {
            continue;
        }
        object = force->anim_set->objects;
        if (object == NULL) {
            continue;
        }
        draw_matrix = NuSpecialGetDrawMtx(&object->special);
        NuSpecialDrawAt(&force->along_socket, draw_matrix);
        if (force->config_flags & GIZFORCE_CONFIG_REFLECTION) {
            reflection_height = force->vertical_range + draw_matrix->m31;
            if (MatrixReflection(draw_matrix, 2, reflection_height, WORLD->current_level->reflection_y, &reflection)) {
                NuRndrStartReflectionRender(0);
                NuSpecialDrawAt(&force->along_socket, &reflection);
                NuRndrEndReflectionRender();
            }
        }
    }
    ResetShadowMapRendering();
}

struct Unk00487280Cam {
    char pad0[0x7c];
    u8 flags;
};

struct Unk004851f0World {
    char pad0[0x130];
    Unk00487280Cam *cam;
};

struct Unk004851f0Player {
    u8 pad0[0x1fc - 0x0];
    u8 flags;
    u8 pad1fd[0xb4c - 0x1fd];
    i32 b64;
    u8 padb50[0xb54 - 0xb50];
    f32 b6c;
    u8 padb58[0xb6a - 0xb58];
    u8 b82;
    u8 padb6b[0xb6c - 0xb6b];
};

// from lb1 legogame/gizactions_unk.cpp
i32 FUN_004851f0() {
    i32 index;
    i32 found = 0;
    if (((Unk004851f0World *)WORLD)->cam == 0 || !(((Unk004851f0World *)WORLD)->cam->flags & 0x40)) {
        index = 0;
        while (!found && index < 2) {
            Unk004851f0Player *object = (Unk004851f0Player *)Player[index];
            if (object != 0 && (object->flags & 0x80) != 0 && object->b6c > 0.0f && object->b64 != 0 && object->b82 == 0) {
                found = 1;
            } else {
                ++index;
            }
        }
        if (found) {
            return 1;
        }
    }
    return 0;
}

i32 GizForce_StoodOnForce(GIZFORCE *force, GAMEOBJECT *object) {
    GAMEANIMOBJ *animation;
    if (!(force->runtime_flags & GIZFORCE_ON_PLATFORM) || object->terrain_platform_id == -1) {
        return 0;
    }
    for (animation = force->anim_set->objects; animation != NULL; animation = animation->next) {
        if (animation->force_data->platform_id == object->terrain_platform_id) {
            return 1;
        }
    }
    return 0;
}

u16 GizForces_AngleToForce(NUVEC *position, GIZFORCE *force) {
    f32 dz = force->position.z - position->z;
    return NuAtan2D(force->position.x - position->x, dz);
}

i32 GizForce_AnimComplete(char *o) {
    if (o && *(char **)(o + 0x28)) {
        char *p = *(char **)(o + 0x28);
        if (*(u8 *)(o + 0xa0) & 0x40) {
            if (*(i32 *)(p + 0x18) != 0) {
                return 0;
            }
        } else if (*(i32 *)(p + 0x18) != 2) {
            return 0;
        }
    }
    return 1;
}

struct Sub004875b0 {
    char pad0[0x18];
    i32 state;
};

struct Giz00485520 {
    char pad0[0x28];
    Sub004875b0 *sub;
    char pad1[0x4c - 0x2c];
    f32 f4c;
    char pad2[0x74 - 0x50];
    u32 f74;
    char pad3[0xa0 - 0x78];
    u32 fa0;
};

i32 GizForce_Complete(Giz00485520 *g) {
    if (g->f74 & 2) {
        return 0;
    }
    if (g->f4c > 0.0f && !(g->fa0 & 0x2000)) {
        return 0;
    }
    if ((g->f74 & 0x40) && !(g->fa0 & 0x800)) {
        return 0;
    }
    if (g->sub == NULL) {
        return 1;
    }
    if (g->fa0 & 0x40) {
        if (g->sub->state != 0) {
            return 0;
        }
    } else if (g->sub->state != 2) {
        return 0;
    }
    return 1;
}

i32 GizForce_GameObjUsingForce(GAMEOBJECT *object, GIZFORCE *force) {
    return force != NULL && object != NULL && object->player.character_context == CHARACTER_CONTEXT_FORCE &&
           object->gizforce_target == force;
}

i32 GizForces_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_force;
    }
    return 0;
}

extern "C" void GizForces_AddGizmos(GIZMOSYS *giz, i32 type, void *world, void *data) {
    GIZFORCESYS *s = (GIZFORCESYS *)data;
    i32 i;
    if (s == NULL) {
        return;
    }
    for (i = 0; i < s->count; ++i) {
        if (NuStrLen(s->forces[i].name) != 0) {
            AddGizmo(giz, type, NULL, &s->forces[i]);
        }
    }
}
