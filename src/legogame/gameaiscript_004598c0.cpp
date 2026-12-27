// legogame/gameaiscript_004598c0.cpp: ported from saga-pc (tools/mapping/port.py).
#define _CRT_SECURE_NO_DEPRECATE // NOLINT(readability-identifier-naming): VC8 CRT selector.
#include "gameapi/ai/aisys/gameaiscript.h"
#include "gameapi/part.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/ai/core/aisysall.h"
#include "legoapi/ai/game/starwars_gameai.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/cutscenes/cutscenes.h"
#include "legoapi/cutscenes/gcutscn.h"
#include "legoapi/cutscenes/minicamcut.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmo/base/gizflow.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmo/object/takeoverobjects.h"
#include "legoapi/gizmos/door/spinner.h"
#include "legoapi/gizmos/object/hatmachine.h"
#include "legoapi/gizmos/door/zipups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizobstacles.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/object/lever.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/gizmos/trigger/gizspecial.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolt.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/collect/shard.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/objects/cable.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/items/objects/objectsall.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/missions.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "legogame/startup.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nuspline.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nulist.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "legoapi/gizmos/door/gizspinner.h"
#include "legoapi/actions/character/speederchase.h"
#include "legoapi/world/levels/episodeIII.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" f32 guided_speed = 30.0f;
extern "C" f32 guided_life = 8.0f;
extern "C" f32 guided_start_time = 0.5f;
extern "C" i32 guided_rotate_speed = 240000;

struct AISYS_s;

struct AISYS_s;

void GuidedMissile_Move(PART *part, f32 time) {
    NUVEC position;
    NUVEC scale;
    GAMEOBJECT *recipient = part->recipient;
    f32 rotate_speed;
    if (part->scale_time > guided_life) {
        part->spin_rates[3] = (i32)SeekValF((f32)part->spin_rates[3], 0.0f, 2.0f);
    } else if (recipient != NULL && part->scale_time > guided_start_time) {
        NUVEC direction;
        i32 yaw;
        i32 pitch;
        NuVecSub(&direction, &recipient->collision_position, &part->position);
        yaw = NuAtan2D(direction.x, direction.z);
        NuVecRotateY(&direction, &direction, -yaw);
        direction.y = recipient->collision_position.y + 0.5 - part->position.y;
        pitch = -NuAtan2D(direction.y, direction.z);
        part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 1.0f);
        part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 3.0f);
        part->spin_rates[3] = guided_rotate_speed;
    } else {
        part->spin_rates[3] = guided_rotate_speed;
    }
    rotate_speed = (f32)part->spin_rates[3];
    part->rotation_z += (i32)(rotate_speed * FRAMETIME);
    part->velocity.x = 0.0f;
    part->velocity.y = 0.0f;
    part->velocity.z = guided_speed;
    NuVecRotateX(&part->velocity, &part->velocity, part->rotation_x);
    NuVecRotateY(&part->velocity, &part->velocity, part->rotation_y);
    {
        position.x = part->position.x + part->velocity.x * time;
        position.y = part->position.y + part->velocity.y * time + part->gravity * time;
        position.z = part->position.z + part->velocity.z * time;
        NuMtxSetRotationX(&part->transform, NuAngAdd(part->rotation_x, 0x4000));
        NuMtxRotateY(&part->transform, part->rotation_y);
        NuMtxPreRotateY(&part->transform, part->rotation_z);
        NuMtxTranslate(&part->transform, &position);
        if (part->scale_time < 0.2f) {
            scale.x = scale.y = scale.z = part->scale_time / 0.2f;
            NuMtxPreScale(&part->transform, &scale);
        }
        if ((part->active & 0x80) != 0) {
            i32 count = ParticlesPerFrame(1.0f, FRAMETIME);
            NUVEC momentum;
            momentum.x = -part->velocity.x;
            momentum.y = -part->velocity.y;
            momentum.z = -part->velocity.z;
            AddGameDebrisMom(WORLD->game_debris_sys, 0xb, &position, count, &momentum);
        }
    }
}
