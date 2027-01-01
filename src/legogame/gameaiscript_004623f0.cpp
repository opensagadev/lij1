// legogame/gameaiscript_004623f0.cpp: ported from saga-pc (tools/mapping/port.py).
#define _CRT_SECURE_NO_DEPRECATE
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

struct AISYS_s;

struct AISYS_s;

i32 Action_FollowCharacter(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                           f32 elapsed) {
    i32 index;
    char *value;
    APIOBJECT *named;
    GAMEOBJECT *target;
    GAMEOBJECT *owner;
    if (packet == NULL) {
        return 1;
    }
    if (first_time != 0) {
        for (index = 0; index < count; index++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                continue;
            }
            value = NuStrIStr(params[index], "character=");
            if (value != NULL) {
                named = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 10) : NULL;
                processor->action_data_3 = named != NULL ? named->owner : NULL;
            } else if (NuStrICmp(params[index], "ignore_radius") == 0) {
                processor->action_data_1 |= AIFOLLOW_IGNORE_RADIUS;
            } else if (NuStrICmp(params[index], "can_go_off_path") == 0) {
                processor->action_data_1 |= AIFOLLOW_CAN_GO_OFF_PATH;
            } else if (NuStrICmp(params[index], "Opponent") == 0) {
                processor->action_data_3 = packet->opponent;
            } else if (NuStrICmp(params[index], "TakeOverTarget") == 0) {
                owner = ((APIOBJECT *)packet->owner)->owner;
                processor->action_data_3 = owner->takeover_target;
            } else {
                packet->movement_instruction_parameter = AIParamToFloat(processor, params[index]);
            }
        }
    }
    target = (GAMEOBJECT *)processor->action_data_3;
    if (target != NULL) {
        FollowAPIObject((APIOBJECT *)packet->owner, (APIOBJECT *)target, processor->action_data_1, packet->movement_instruction_parameter);
    }
    return 0;
}

struct AIPACKET_s {
    u8 pad0[0x200 - 0x0];
};

struct GFPPacket {
    u8 pad0[0xd0];
    u8 *owner;
    u8 pad1[0x13f - 0xd4];
    u8 goal_speed[0x45];
    f32 param;
};

#define packet ((GFPPacket *)packet_)

struct GFPProc {
    u8 pad0[0x68];
    u8 data1;
    u8 data2;
    u8 pad6a[2];
    void *data3;
};

#define processor ((GFPProc *)processor_)

struct Unk_AIPacketObj {
    u8 pad0[0x25c - 0x0];
};

typedef Unk_AIPacketObj APIOBJECT_s;

struct GFPPad {
    u8 pad0[4];
    u32 b4;
    u32 b8;
};

struct GFPObj {
    u8 gap0[0x1114 - 0x0];
    GFPPad *pad;
};

extern "C" u32 GAMEPAD_SPECIAL;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_GameFollowPlayer(AISYS_s *sys, AISCRIPTPROCESS *processor_, AIPACKET_s *packet_, char **params, i32 count, i32 first_time,
                            f32 elapsed) {
    u8 *object;
    i32 index;
    if (packet == NULL || packet->owner == NULL || *(u8 **)packet->owner == NULL || sys == NULL || *(void **)((u8 *)sys + 0x1698) == NULL) {
        return 1;
    }
    object = *(u8 **)packet->owner;
    if (first_time != 0) {
        for (index = 0; index < count; index++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], packet->goal_speed) != 0) {
                continue;
            }
            if (NuStrICmp(params[index], "ignore_radius") == 0) {
                processor->data1 |= 2;
            } else if (NuStrICmp(params[index], "can_go_off_path") == 0) {
                processor->data1 |= 1;
            } else if (NuStrICmp(params[index], "hold_special_button") == 0) {
                processor->data2 = 1;
            } else if (NuStrICmp(params[index], "nearest") == 0) {
                if (player != NULL && player2 != NULL) {
                    f32 distance = NuVecDist((nuvec_s *)(packet->owner + 0x5c), (nuvec_s *)((u8 *)player + 0x5c), NULL);
                    if (distance <= NuVecDist((nuvec_s *)(packet->owner + 0x5c), (nuvec_s *)((u8 *)player2 + 0x5c), NULL)) {
                        processor->data3 = player;
                    } else {
                        processor->data3 = player2;
                    }
                } else {
                    processor->data3 = player;
                }
            } else if (packet->param == 0.0f) {
                packet->param = AIParamToFloat(processor_, params[index]);
            }
        }
    }
    if ((processor->data3 != NULL ? processor->data3 : (void *)player) == NULL) {
        return 0;
    }
    if ((i8)packet->owner[0x24c] != -1 && drop_back_in_timer > 0.0f) {
        FollowAPIObject((APIOBJECT *)packet->owner, (APIOBJECT *)player, processor->data1, 0.01f);
    } else if ((i8)packet->owner[0x24c] != -1) {
        f32 distance = party_follow_offsets[(i8)packet->owner[0x24c]] + packet->param;
        FollowAPIObject((APIOBJECT *)packet->owner, (APIOBJECT *)player, processor->data1, distance);
    } else if (*(f32 *)(object + 0x12c4) > 0.0f) {
        f32 distance = packet->param + 0.5;
        FollowAPIObject((APIOBJECT *)packet->owner, (APIOBJECT *)player, processor->data1, distance);
    } else {
        FollowAPIObject((APIOBJECT *)packet->owner, (APIOBJECT *)player, processor->data1, packet->param);
    }
    if (processor->data2 != 0) {
        ((GFPPad *)((GFPObj *)object)->pad)->b8 |= GAMEPAD_SPECIAL;
        ((GFPPad *)((GFPObj *)object)->pad)->b4 |= GAMEPAD_SPECIAL;
    }
    return 0;
}
