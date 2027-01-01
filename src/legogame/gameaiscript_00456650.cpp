// legogame/gameaiscript_00456650.cpp: ported from saga-pc.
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

struct GameObject_s;

struct Unk_AIPacketObj {
    GameObject_s *obj; // 0x0
    u8 pad4[0x54 - 0x4];
    struct Unk_GameObject54 *character; // 0x54
    u8 pad58[0x1fc - 0x58];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x25c - 0x200];
};

struct AIPACKET_s {
    AISCRIPTPROCESS process;
    u8 padcc[0xd0 - 0xcc];
    Unk_AIPacketObj *pd0;
    u8 padd4[0x1f0 - 0xd4];
    u32 flags;
    u8 pad1f4[0x2000 - 0x1f4];
};

struct GameObject_s {
    u8 pad0[0x1f8 - 0x0];
    u32 flags1f8; // 0x1f8

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x1374 - 0x200];

    union {
        u32 flags1410;

        struct {
            u32 : 6;
            u32 dont_move : 1;
            u32 dont_set_stopped : 1;
            u32 : 5;
            u32 doomed_take_damage : 1;
            u32 still_do_take_hit_anim : 1;
            u32 : 8;
            u32 b1410_25 : 1;
            u32 invulnerable : 1;
            u32 : 1;
            u32 not_with_party : 1;
        };

        struct {
            u32 : 16;
            u32 still_do_take_hit_anim_1374 : 1;
        };
    }; // 0x1374

    u8 pad1378[0x1390 - 0x1378];
    u32 invulnerable_except; // 0x1390
    u8 pad1394[0x150c - 0x1394];
    i16 type15b0; // 0x150c
    u8 pad150e[0x15b0 - 0x150e];
};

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

static GAMEOBJECT *GetNamedGameObject(void *sys, char *name) {
    APIOBJECT *result;
    if (GetNamedGameObjectCallback != NULL) {
        result = GetNamedGameObjectCallback(sys, name);
        if (result != NULL) {
            return result->owner;
        }
    }
    return NULL;
}

struct AISYS_s;

struct AISYS_s;

// from saga-pc src/legogame/gameaiscript.cpp
extern "C" i32 Action_FollowDirection(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                      f32 elapsed) {
    GAMEOBJECT *object;
    GAMEOBJECT *target;
    APIOBJECT *opponent;
    AILOCATOR *start;
    AILOCATOR *end;
    f32 random;
    f32 distance_squared;
    i32 index;
    char *value;
    NUVEC destination;
    NUVEC difference;
    start = NULL;
    end = NULL;
    if (packet == NULL || packet->owner == NULL || ((APIOBJECT *)packet->owner)->owner == NULL) {
        return 1;
    }
    object = ((APIOBJECT *)packet->owner)->owner;
    if (first_time != 0) {
        processor->action_pos.x = 0.0f;
        processor->action_pos.y = 0.0f;
        processor->action_pos.z = 1.0f;
        random = NuRandFloat();
        for (index = 0; index < count; index++) {
            value = NuStrIStr(params[index], "start=");
            if (value != NULL) {
                start = AIPathFindLocator(system, value + 6);
            } else if ((value = NuStrIStr(params[index], "end=")) != NULL) {
                end = AIPathFindLocator(system, value + 4);
            } else if ((value = NuStrIStr(params[index], "firerange")) != NULL) {
                processor->action_data_4 = AIParamToFloat(processor, value + 10);
            } else if ((value = NuStrIStr(params[index], "fireinterval")) != NULL) {
                processor->action_data_5 = AIParamToFloat(processor, value + 13);
            }
        }
        if (start != NULL && end != NULL) {
            NuVecSub(&processor->action_pos, &end->position, &start->position);
            NuVecNorm(&processor->action_pos, &processor->action_pos);
        }
        processor->action_timer = random * processor->action_data_5;
        NuVecScale(&processor->action_pos, &processor->action_pos, direction_scale);
    }
    NuVecAdd(&destination, &object->position, &processor->action_pos);
    AIMoveInstruction(packet, &destination, 0.0f, NULL, AIMOVE_TO_DESTINATION, 0.0f);
    if (processor->action_data_4 > 0.0f && packet->opponent != NULL && packet->opponent->ai != NULL && packet->opponent->owner != NULL) {
        distance_squared = NuVecDistSqr(&((APIOBJECT *)packet->owner)->position, &packet->opponent->position, &difference);
        opponent = packet->opponent;
        if ((((u64)1 << opponent->object_id) & WORLD->object_sys->line_of_sight[object->object_id]) != 0 &&
            object->model_draw_result != 0 && distance_squared < processor->action_data_4 * processor->action_data_4) {
            target = opponent->owner;
            if (opponent->dead == 0 || target->invulnerable_timer > 0.0f) {
                processor->action_timer -= elapsed;
                if (packet->opponent->dead == 0 && processor->action_timer <= 0.0f) {
                    processor->action_timer = (f32)(NuRandFloat() * processor->action_data_5 + 0.5 * processor->action_data_5);
                    object->player.pad->buttons_pressed |= GAMEPAD_ACTION;
                    object->script_fire_target = packet->opponent->owner;
                }
            }
        }
    }
    return 0;
}

// from saga-pc src/legogame/gameaiscript.cpp
extern "C" i32 Action_PressSpecialButton(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed) {
    i32 index;
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    // MATCH-EXCEPTION: the original tests the loaded object again (probably a macro-expanded guard).
    if (object == NULL) {
        return 1;
    }
    if (first_time) {
        for (index = 0; index < param_count; ++index) {
            if (NuStrICmp(params[index], "hold_button") == 0) {
                processor->action_data_1 = 1;
            }
        }
    }
    object->player.pad->buttons_pressed |= GAMEPAD_SPECIAL;
    if (processor->action_data_1 != 0) {
        object->player.pad->buttons_held |= GAMEPAD_SPECIAL;
        return 0;
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_PressTagButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
        GAMEOBJECT *object = packet->owner->objptr;
        if (object != 0) {
            object->player.pad->buttons_pressed |= GAMEPAD_TAG;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_PressActionButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                        f32 time) {
    if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
        GAMEOBJECT *object = packet->owner->objptr;
        if (object != 0) {
            object->player.pad->buttons_pressed |= GAMEPAD_ACTION;
            object->portal_flags |= (0x1000 | 0x80);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_UseWeapon(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
        GAMEOBJECT *object = packet->owner->objptr;
        if (object != 0) {
            object->portal_flags |= 0x80000000;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetIgnorePlayerItemsTargetting(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc,
                                                     int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    u32 ignore = 0;
    i32 reset = 0;
    APIOBJECT *api;
    char *s;
    i32 i;
    if (flags) {
        if (packet && packet->owner && packet->owner->objptr) {
            obj = packet->owner->objptr;
        }
        for (i = 0; i < argc; i++) {
            if ((s = NuStrIStr(args[i], "character="))) {
                if (GetNamedGameObjectCallback && (api = GetNamedGameObjectCallback(sys, s + 10))) {
                    obj = api->owner;
                } else {
                    obj = 0;
                }
            } else if (NuStrIStr(args[i], "RESET")) {
                reset = 1;
            } else if ((s = NuStrIStr(args[i], "ignore="))) {
                if (!NuStrICmp(s + 7, "all")) {
                    ignore |= 1;
                }
            }
        }
        if (reset == 1) {
            obj->ignored_player_items = ignore;
        } else {
            obj->ignored_player_items |= ignore;
        }
    }
    return 1;
}

struct AIPATHSYS_s;
struct AICREATURE_s;
struct AILOCATOR_s;
struct AILOCATORSET_s;
struct AIAREA_s;
struct GameObject_s;
struct Unk_GameObject54;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AIPATHCNX_s;

struct AIROW_s {
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[0x34 - 0x32];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    }; // 0x34
};

struct AIGROUP_s {
    APIOBJECT_s *leader; // 0x00
    i16 rotation_speed;  // 0x04
    u8 row_count;        // 0x06
    u8 member_count;     // 0x07
    u8 count_across;     // 0x08
    u8 pad9[0xc - 0x9];
    APIOBJECT_s *members[16]; // 0x0c
    i32 member_is_alive;      // 0x4c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    }; // 0x50

    AIROW_s rows[4]; // 0x54
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

struct AISYS_s {
    void *storage;                // 0x00
    VARIPTR storage_end;          // 0x04
    VARIPTR storage_cursor;       // 0x08
    i32 storage_size;             // 0x0c
    VARIPTR script_buffer;        // 0x10
    VARIPTR script_buffer_end;    // 0x14
    VARIPTR script_buffer_start;  // 0x18
    char *script_names[0x80];     // 0x1c
    AIPATHSYS_s *path_sys;        // 0x21c
    i32 creature_count;           // 0x220
    AICREATURE_s *creatures;      // 0x224
    NULISTHDR scripts;            // 0x228
    i32 locator_count;            // 0x230
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
    i32 area_count;               // 0x240
    AIAREA_s *areas;              // 0x244
    AIGROUP_s groups[16];         // 0x248
    i32 antinode_count;           // 0x1688
    AIANTINODE *antinodes;        // 0x168c
    u8 pad1690[0x1692 - 0x1690];
    u8 flags1692; // 0x1692
    u8 pad1693[0x1698 - 0x1693];
    APIOBJECT_s *player_1; // 0x1698
    APIOBJECT_s *player_2; // 0x169c
    NUGSCN_s *scene;       // 0x16a0
};

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetInvulnerable(struct AISYS *sys_, struct AISCRIPTPROCESS *process_, struct AIPACKET *packet_, char **args, int argc,
                                      int flags, f32 time) {
    struct AISYS_s *sys = (struct AISYS_s *)sys_;
    struct AISCRIPTPROCESS *process = (struct AISCRIPTPROCESS *)process_;
    struct AIPACKET_s *packet = (struct AIPACKET_s *)packet_;
    u32 except = 0;
    i32 enabled = 1;
    i32 type_count = 0;
    i32 still_take_hit = 0;
    GameObject_s *obj = NULL;
    i32 types[10];
    if (flags == 0) {
        return 1;
    }
    if (packet != NULL && (*(struct Unk_AIPacketObj **)((u8 *)packet + 0xd0)) != NULL &&
        (*(struct Unk_AIPacketObj **)((u8 *)packet + 0xd0))->obj != NULL) {
        obj = (*(struct Unk_AIPacketObj **)((u8 *)packet + 0xd0))->obj;
    }
    for (i32 i = 0; i < argc; i++) {
        char *value = NuStrIStr(args[i], "type");
        if (value != NULL) {
            if (LevelCharacterTypeIDFn != NULL && ((i32(*)(i32))LevelCharacterGlobalIDFn) != NULL) {
                i32 local_type = LevelCharacterTypeIDFn(value + 5);
                if (local_type != 0xff) {
                    i32 global_type = ((i32(*)(i32))LevelCharacterGlobalIDFn)(local_type);
                    if (global_type != -1 && type_count < 10) {
                        types[type_count++] = global_type;
                    }
                }
            }
        } else if ((value = NuStrIStr(args[i], "character=")) != NULL) {
            obj = (struct GameObject_s *)GetNamedGameObjectInl((struct AISYS *)sys, value + 10);
        } else if ((value = NuStrIStr(args[i], "except=")) != NULL) {
            value += 7;
            if (NuStrICmp(value, "ALL") == 0) {
                except = 0xffffffff;
            } else if (NuStrICmp(value, "HIT_BY_AI") == 0) {
                except |= 2;
            } else if (NuStrICmp(value, "HIT_BY_PLAYER") == 0) {
                except |= 0x4;
            } else if (NuStrICmp(value, "HIT_BY_GOODY") == 0) {
                except |= 0x8;
            } else if (NuStrICmp(value, "HIT_BY_BADDY") == 0) {
                except |= 0x10;
            } else if (NuStrICmp(value, "HIT_BY_NEUTRAL") == 0) {
                except |= 0x20;
            } else if (NuStrICmp(value, "PUNCH") == 0) {
                except |= 0x40;
            } else if (NuStrICmp(value, "BOLT") == 0) {
                except |= 0x80;
            } else if (NuStrICmp(value, "STREAK") == 0) {
                except |= 0x100;
            } else if (NuStrICmp(value, "SLAM") == 0) {
                except |= 0x200;
            } else if (NuStrICmp(value, "ZAP") == 0) {
                except |= 0x400;
            } else if (NuStrICmp(value, "BASH") == 0) {
                except |= 0x2000;
            } else if (NuStrICmp(value, "HITBYWHIP") == 0) {
                except |= 0x8000;
            } else if (NuStrICmp(value, "HITBYTHROWNITEM") == 0) {
                except |= 0x20000;
            }
        } else if ((value = NuStrIStr(args[i], "include=")) != NULL) {
            value += 8;
            if (NuStrICmp(value, "HIT_BY_AI") == 0) {
                except &= ~2;
            } else if (NuStrICmp(value, "HIT_BY_PLAYER") == 0) {
                except &= ~4;
            } else if (NuStrICmp(value, "HIT_BY_GOODY") == 0) {
                except &= ~8;
            } else if (NuStrICmp(value, "HIT_BY_BADDY") == 0) {
                except &= ~0x10;
            } else if (NuStrICmp(value, "HIT_BY_NEUTRAL") == 0) {
                except &= ~0x20;
            } else if (NuStrICmp(value, "PUNCH") == 0) {
                except &= ~0x40;
            } else if (NuStrICmp(value, "BOLT") == 0) {
                except &= ~0x80;
            } else if (NuStrICmp(value, "STREAK") == 0) {
                except &= ~0x100;
            } else if (NuStrICmp(value, "SLAM") == 0) {
                except &= ~0x200;
            } else if (NuStrICmp(value, "ZAP") == 0) {
                except &= ~0x400;
            } else if (NuStrICmp(value, "BASH") == 0) {
                except &= ~0x2000;
            } else if (NuStrICmp(value, "HITBYWHIP") == 0) {
                except &= ~0x8000;
            } else if (NuStrICmp(value, "HITBYTHROWNITEM") == 0) {
                except &= ~0x20000;
            }
        } else if (NuStrICmp(args[i], "FALSE") == 0) {
            enabled = 0;
        } else if (NuStrICmp(args[i], "still_do_take_hit_anim") == 0) {
            still_take_hit = 1;
        }
    }
    if (type_count != 0) {
        GameObject_s *candidate = ((struct GameObject_s *)Obj);
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
            u32 candidate_flags = candidate->flags1fc;
            if (!(candidate_flags & 1) || !(candidate_flags & 0x1000) || !(candidate->flags1f8 & 0x400)) {
                continue;
            }
            for (i32 j = 0; j < type_count; j++) {
                if (candidate->type15b0 == types[j]) {
                    candidate->invulnerable_except = except;
                    if (enabled) {
                        candidate->invulnerable = 1;
                        candidate->still_do_take_hit_anim = still_take_hit;
                    } else {
                        candidate->invulnerable = 0;
                    }
                }
            }
        }
    } else if (obj != NULL && (obj->flags1f8 & 0x400)) {
        obj->invulnerable_except = except;
        if (enabled) {
            obj->invulnerable = 1;
            obj->still_do_take_hit_anim = still_take_hit;
        } else {
            obj->invulnerable = 0;
        }
    }
    return 1;
}

struct Unk_GameObject54 {
    u8 pad0[0x3c - 0x0];
};

extern u8 (*g_unk00ad68ec)(char *name);
extern i32 (*g_unk00ad68fc)(i32 id);

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_DontAvoidCharacter(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                         f32 time) {
    i32 enabled = 1;
    GAMEOBJECT *dont_avoid = 0;
    GAMEOBJECT *obj = 0;
    APIOBJECT *api;
    char *s;
    i32 i;
    if (flags) {
        if (packet && packet->owner && packet->owner->objptr) {
            obj = packet->owner->objptr;
        }
        for (i = 0; i < argc; i++) {
            if (NuStrIStr(args[i], "character=myself")) {
            } else if ((s = NuStrIStr(args[i], "character="))) {
                if (GetNamedGameObjectCallback && (api = GetNamedGameObjectCallback(sys, s + 10))) {
                    obj = api->owner;
                } else {
                    obj = 0;
                }
            } else if (NuStrIStr(args[i], "dont_avoid=myself")) {
                dont_avoid = obj;
            } else if ((s = NuStrIStr(args[i], "dont_avoid="))) {
                if (GetNamedGameObjectCallback && (api = GetNamedGameObjectCallback(sys, s + 11))) {
                    dont_avoid = api->owner;
                } else {
                    dont_avoid = 0;
                }
            } else if (!NuStrICmp(args[i], "FALSE")) {
                enabled = 0;
            }
        }
        if (obj && dont_avoid) {
            obj->ai_packet.dont_avoid_character = enabled ? dont_avoid : 0;
        }
    }
    return 1;
}

i32 Action_GameDontPush(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5, f32 param_6) {
    i32 index;
    GAMEOBJECT *object;
    i32 dont_push;
    i32 types[10];
    i32 type_count;
    i32 type_index;
    i32 object_index;
    GAMEOBJECT *candidate;
    char *value;
    i32 local_type;
    i32 global_type;

    dont_push = 1;
    type_count = 0;
    object = NULL;
    if (param_5 == 0) {
        return 1;
    }

    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }

    for (index = 0; index < param_4; ++index) {
        value = NuStrIStr(params[index], "type");
        if (value != NULL) {
            if (LevelCharacterTypeIDFn != NULL && LevelCharacterGlobalIDFn != NULL) {
                local_type = LevelCharacterTypeIDFn(value + 5);
                if (local_type != 0xff) {
                    global_type = LevelCharacterGlobalIDFn(local_type);
                    if (global_type != -1 && type_count < 10) {
                        types[type_count++] = global_type;
                    }
                }
            }
            continue;
        }
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            object = GetNamedGameObject(sys, value + 10);
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            dont_push = 0;
        }
    }
    if (type_count != 0) {
        candidate = Obj;
        for (object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index, ++candidate) {
            if ((candidate->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (candidate->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
                !candidate->creature) {
                continue;
            }
            for (type_index = 0; type_index < type_count; ++type_index) {
                if (candidate->id == types[type_index]) {
                    candidate->flags_1fc_word = (candidate->flags_1fc_word & ~APIOBJECT_FLAG_DONT_PUSH) | ((dont_push & 1) << 1);
                }
            }
        }
    } else if (object != NULL) {
        object->flags_1fc_word = (object->flags_1fc_word & ~APIOBJECT_FLAG_DONT_PUSH) | ((dont_push & 1) << 1);
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_PressJumpButton(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
        GAMEOBJECT *object = packet->owner->objptr;
        if (object != 0) {
            object->player.pad->buttons_pressed |= GAMEPAD_JUMP;
        }
    }
    return 1;
}
