// legogame/game.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/actions/combat/hits.h"
#include "legoapi/actions/movement/pushing.h"
#include "legoapi/ai/core/gameai.h"
#include "legoapi/ai/game/aitrigger.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/ai/game/lsw_hub_ai.h"
#include "legoapi/audio/audio.h"
#include "legoapi/audio/radio.h"
#include "legoapi/audio/sfx.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/core/customiser.h"
#include "legoapi/characters/core/playeritems.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/action_info.h"
#include "legoapi/characters/motion/animation_ids.h"
#include "legoapi/characters/motion/charpivot.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/core/input/timing.h"
#include "legoapi/core/net/netplay.h"
#include "legoapi/core/startup/text.h"
#include "legoapi/cutscenes/cutscenes.h"
#include "legoapi/cutscenes/minicamcut.h"
#include "legoapi/gizmo/base/gizflow.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmo/object/takeoverobjects.h"
#include "legoapi/gizmos/door/spinner.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/object/gizobstacles.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolt.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/collect/minikits.h"
#include "legoapi/items/collect/shard.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/fx/explosions.h"
#include "legoapi/items/fx/pulses.h"
#include "legoapi/items/fx/ripples.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/objectsall.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamehint.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/customise.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "legoapi/menus/screens/gamestructure.h"
#include "legoapi/menus/screens/menu.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/menus/screens/store.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/screen.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episode.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeIV.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/episodeVI.h"
#include "legoapi/world/levels/hub.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/missions.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "legogame/gamestatus.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvideo.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nusound/nusound.h"
#include "nu2api/nuwin32/Stubs.h"
#include <string.h>
#include <stdio.h>
#include "legoapi/characters/motion/charplatforms.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/items/objects/grabber.h"
#include "legoapi/items/objects/legoapi_traffic.h"
#include "legoapi/world/world_shared.h"
#include "legoapi/items/collect/detonator.h"
#include "legoapi/actions/character/transform.h"
#include "nu2api/nu3d/nurndr.h"
#include "legoapi/characters/motion/chris.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {}
extern "C" {}

extern "C" {}
extern "C" { /* character id fixed up from "PenguinBomb" */
}

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {
    // Not paired with a LIJ1 address: the functions here need it.
    static void PartCollidePC(PART *part, i32 three_dimensional) {
        i32 i;
        i32 slot;
        i32 count;
        NUVEC minimum;
        NUVEC maximum;
        NUVEC direction;
        GIZMOPICKUP pickup;
        GAMEOBJECT *object;
        GAMEOBJECT *api;
        TORPEDOPACKET *packet;
        PLAYERCHARACTERCONFIG *character;
        i8 context;
        u64 flags;
        i32 effect;
        f32 speed;
        u16 angle;
        minimum.x = part->position.x - part->collision_radius;
        maximum.x = part->collision_radius + part->position.x;
        minimum.y = part->position.y - part->collision_radius;
        maximum.y = part->collision_radius + part->position.y;
        minimum.z = part->position.z - part->collision_radius;
        maximum.z = part->collision_radius + part->position.z;
        object = Obj;
        api = Obj;
        slot = (i32)(((u8 *)part - (u8 *)Part) / sizeof(PART));
        for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object, ++api) {
            if ((api->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (api->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
                api->dead != 0) {
                continue;
            }
            context = object->player.character_context;
            if ((CInfo[context].flags & 0x8000) != 0 || (object->player.flags_e20 & 0x20) != 0) {
                continue;
            }
            if (part->player_mask == 0) {
                if (object == part->owner) {
                    if (part->scale_time < 0.5f) {
                        continue;
                    }
                } else if (api->player_index != -1 && part->scale_time < 0.25f) {
                    continue;
                }
            } else if ((part->flags & PART_FLAG_THROWN) == 0 && part->owner == object) {
                continue;
            }
            if (context == CHARACTER_CONTEXT_BEEN_TAKEN_OVER || context == CHARACTER_CONTEXT_EATEN || context == CHARACTER_CONTEXT_GET_IN) {
                continue;
            }
            if ((part->flags & PART_FLAG_IGNORE_CREATURE) != 0 && (i8)part->hostility_group == api->object_id) {
                continue;
            }
            if ((part->flags & PART_FLAG_ACTIVE_CHARACTERS_ONLY) != 0 && (api->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0) {
                continue;
            }
            if (minimum.x > api->collision_max.x || maximum.x < api->collision_min.x || minimum.z > api->collision_max.z ||
                maximum.z < api->collision_min.z) {
                continue;
            }
            if (three_dimensional != 0) {
                if ((api->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0 && (part->flags & PART_FLAG_COLLECTIBLE) != 0) {
                    goto collect_pickup;
                }
                if (minimum.y > api->collision_max.y || maximum.y < api->collision_min.y) {
                    continue;
                }
            }
            if ((part->flags & PART_FLAG_COLLECTIBLE) == 0) {
                character = api->character_data->game_character;
                if ((character->flags_090 & CHARACTER_RUNTIME_GHOST) != 0) {
                    continue;
                }
                if (!SphereSphereOverlapScaleY(&part->position, part->collision_radius, part->collision_radius, &api->collision_position,
                                               api->collision_radius, api->bounds_half_height)) {
                    continue;
                }
                if (!((part->active & PART_STATE_STOPPED) != 0 && (part->flags & 0x1000008) == 0x1000008)) {
                    KillPart(part, 1);
                }
                if ((part->flags & PART_FLAG_DAMAGE_CHARACTERS) != 0 &&
                    !((part->flags & 0x1000000) != 0 && (part->active & PART_STATE_STOPPED) != 0) &&
                    ((api->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 || (part->flags & 0x800000) == 0)) {
                    flags = CInfo[(object->player.character_context)].flags;
                    if ((flags & 0x4000000) != 0 ||
                        ((flags & 0x8000000) != 0 && (object->player.context_variant_flags & APIOBJECT_CONTEXT_INVULNERABLE) != 0)) {
                        if (object->id == id_BOB) {
                            effect = (object->flags_ef0 & 0x200) != 0 ? 2 : 3;
                        } else if (object->player.blade_index != -1) {
                            effect = BladeTab[object->player.blade_index].hit_effect;
                        } else {
                            effect = -1;
                        }
                        DeflectPart(part, object, GameDeflectPartSpeed, GameDeflectPartGravity, 0, effect);
                    } else {
                        GameCam_Judder(GameCam, 0.2f, 0, NULL);
                        ReleaseBuildIt(object, 0);
                        ReleasePush(object);
                        if (object->player.shield_scale >= 1.0f) {
                            ObjHitShield(part->owner, object, object->player.shield_hitpoints, NULL);
                        } else if (CannotKill(object)) {
                            NewRumble(part->owner->player.pad->bound_pad, 0.5f, 0);
                            NewRumble(object->player.pad->bound_pad, 0.5f, 0);
                        } else {
                            ObjHitObj((part->flags & PART_FLAG_CAN_DAMAGE_OWNER) != 0 ? NULL : part->owner, object, part->damage,
                                      (u16)(part->force_flags), 0, 1);
                        }
                    }
                }
                if (api->dead != 0 || (api->flags_1fc_word & APIOBJECT_FLAG_DONT_PUSH) != 0) {
                    continue;
                }
                if ((part->active & PART_IN_USE) == 0) {
                    speed = api->character_data->game_character->run_speed;
                    if (api->scaled_radius > 1.0f) {
                        speed /= api->scaled_radius;
                    }
                    NuVecNorm(&direction, &part->velocity);
                    api->velocity.x += direction.x * speed;
                    api->velocity.z += direction.z * speed;
                }
                if ((part->flags & 0x2000000) != 0 && ((part->flags & 0x4000000) == 0 || (part->active & PART_STATE_STOPPED) != 0)) {
                    angle = NuAtan2D(api->position.x - part->position.x, api->position.z - part->position.z);
                    api->movement_direction_x = NuTrigTable[angle >> 1] * api->character_data->game_character->run_speed;
                    api->movement_direction_z =
                        NuTrigTable[((angle + 0x4000) >> 1) & 0x7fff] * api->character_data->game_character->run_speed;
                }
            } else {
            collect_pickup:
                if ((part->active & PART_STATE_STOPPED) == 0) {
                    if (part->part_id != 0xcb || !(part->scale_time >= 0.5f) ||
                        (VehicleArea == 0 && (object->current_hp <= 0 || object->current_hp >= object->max_hitpoints))) {
                        if (part->part_id == 0xcb) {
                            continue;
                        }
                        if (!(part->scale_time >= (f64)(slot % 11) * (f64)0.05f + 0.75)) {
                            continue;
                        }
                    }
                }
                if ((api->flags_1f8 & 0x40000) != 0) {
                    KillPart(part, 2);
                    continue;
                }
                if (part->part_id == 0xcb) {
                    CollectHitPoint(object, &part->position, 1);
                    KillPart(part, 2);
                } else if (part->part_id == 0xd0) {
                    CollectPowerUp(object, &part->position, part->rotation_y, 1);
                    KillPart(part, 2);
                } else if (part->player_mask == 3) {
                    if ((api->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0) {
                        continue;
                    }
                    if (object->player.torpedo == NULL) {
                        continue;
                    }
                    count = object->player.torpedo->count;
                    packet = object->player.torpedo;
                    if (count < getMaxTorpedos(object)) {
                        packet->pickup_positions[count] = part->position;
                        object->player.torpedo->pickup_data[object->player.torpedo->count] = part->pickup_data[0];
                        object->player.torpedo->pickup_flags[object->player.torpedo->count] = part->pickup_data[1];
                        ++object->player.torpedo->count;
                        object->player.torpedo->pickup_timer = 0.0f;
                        object->player.torpedo->pickup_state = 0;
                        KillPart(part, 2);
                    }
                } else {
                    SetCoinType(part->part_id, &pickup);
                    GizmoPickup_CollectCoin(WORLD, &part->position, pickup.type_index, pickup.model_variant, object, 1);
                    KillPart(part, 2);
                }
            }
        }
    }

    // FUNCTION: LEGOINDY 0x004317e0
    void PartCollide_2D(PART *part) {
        PartCollidePC(part, 0);
    }

    // FUNCTION: LEGOINDY 0x00431800
    void PartCollide_3D(PART *part) {
        PartCollidePC(part, 1);
    }
}
extern "C" {}

extern "C" {}
extern "C" {}
