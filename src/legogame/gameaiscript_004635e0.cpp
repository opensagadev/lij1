// legogame/gameaiscript_004635e0.cpp: ported from saga-pc.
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

i32 FUN_00599af0(struct GameObject_s *object);

SAGA_DEFINE_VUVEC_CONSTANTS()

struct AISYS_s;

struct AISYS_s;

i32 Action_HelpWithTriggers(AISYS *unused0, AISCRIPTPROCESS *processor, AIPACKET *packet, char **unused3, i32 unused4, i32 unused5,
                            f32 elapsed);

extern "C" i32 Action_UseTriggerSet(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                                    f32 elapsed) {
    GAMEOBJECT *object;
    AITRIGGERSET_s *set;
    i32 index;
    char *value;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL || system == NULL || system->player_1 == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    if (first_time && WORLD->ai_trigger_set != NULL) {
        for (index = 0; index < count; ++index) {
            value = NuStrIStr(params[index], "set=");
            if (value != NULL) {
                i32 set_number = (i32)AIParamToFloat(processor, value + 4);
                if ((u32)set_number - 1u <= 31u) {
                    processor->action_data_3 = &WORLD->ai_trigger_set->sets[set_number - 1];
                }
            }
        }
    }
    set = (AITRIGGERSET_s *)processor->action_data_3;
    if (set != NULL) {
        object->active_trigger_set = set;
        set->flags_word |= 2;
        Action_HelpWithTriggers(system, processor, packet, params, count, first_time, elapsed);
    }
    return 0;
}

struct AIPATHCNX_s {                 // size 0x28
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    u32 unknown_24;                  // 0x24
};

struct AIPATHNODE_s {            // size 0x5c
    char *name;                  // 0x00
    NUVEC position;              // 0x04
    f32 radius;                  // 0x10
    f32 radius_squared;          // 0x14
    f32 min_height;              // 0x18
    f32 min_height_offset;       // 0x1c
    f32 max_height;              // 0x20
    f32 max_height_offset;       // 0x24
    u8 connection_count;         // 0x28
    u8 flags;                    // 0x29
    u8 has_special;              // 0x2a
    u8 runtime_flags;            // 0x2b
    i16 path_flags;              // 0x2c
    u8 distance_cache_nodes[2];  // 0x2e
    u8 special_route_index;      // 0x30
    u8 pad_31[3];                // 0x31
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

struct AIPATHROUTE_s {     // size 0x28
    char *name;            // 0x00
    u8 *node_routes;       // 0x04
    u8 *node_directions;   // 0x08
    u8 *exit_nodes;        // 0x0c
    u8 route_count;        // 0x10
    u8 exit_node_count;    // 0x11
    u8 pad_12[2];          // 0x12
    u8 **route_nodes;      // 0x14
    u32 character_mask[4]; // 0x18
};

// TCS layouts (saga-pc gameapi/ai/aisys/aisys.h), grown to LB1's sizes.
struct AIPATHNODELINK_s {    // size 0x4
    u8 node_index;           // 0x0
    u8 unknown_1;            // 0x1
    i16 special_route_index; // 0x2
};

struct AIPATH_s {                     // size 0xa8
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};

typedef struct TECHNOTYPE {
    char *name; // 0x00
    i32 i04;
    i32 i08;
    i32 i0c;
    i16 animation; // 0x10
    u16 flags;     // 0x12
    u8 b14;        // 0x14
    char b15;      // 0x15, pickup platform type, -1 for none
    i16 s16;
    i16 s18;
    i16 s1a;

    struct {
        i16 id;
        i16 s02;
        i32 pad[4];
    } slots[6]; // 0x1c

    i32 i94;
    i32 i98;
    i16 s9c;
    i16 sfx; // 0x9e
} TECHNOTYPE;

struct Unk_GameObject112c {
    u8 pad0[0x8 - 0x0];
    u32 buttons_pressed; // 0x8
    u8 padc[0x5c - 0xc];
};

struct GameObject_s {
    u8 pad0[0x5c - 0x0];
    nuvec_s position;
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position;
    u8 pad8c[0x2fc - 0x8c];
    void *action_data_3;
    u8 pad300[0x330 - 0x300];
    f32 action_timer;
    u8 pad334[0x3e8 - 0x334];
    struct AIPATH_s *path;
    u8 pad3ec[0x48c - 0x3ec];
    u32 capabilities;
    u8 pad490[0x9a8 - 0x490];
    TECHNO *techno;
    u8 pad9ac[0x9c3 - 0x9ac];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    char character_context;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 context_variant_flags;
    u8 pad9d0[0x1114 - 0x9d0];
    Unk_GameObject112c *p112c;
    u8 pad1118[0x1374 - 0x1118];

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
    };

    u8 pad1378[0x15b0 - 0x1378];
};

struct Unk_AIPacketObj {
    GameObject_s *obj; // 0x0
    u8 pad4[0x25c - 0x4];
};

typedef Unk_AIPacketObj APIOBJECT_s;

struct AIPACKET_s {
    AISCRIPTPROCESS process; // 0x0
    u8 padc8[0xd0 - 0xc8];
    APIOBJECT_s *owner;
    u8 padd4[0x14c - 0xd4];
    nuvec_s terrain_origin;
    AIPATHINFO path_info;
    u8 pad174[0x184 - 0x174];
    f32 movement_instruction_parameter;
    u8 pad188[0x1ec - 0x188];
    u32 flags; // 0x1f0
    u8 pad1f4[0x200 - 0x1f4];
};

// GIZLEVER view for Action_PullLever.
struct Unk00463730Lever {
    u8 pad0[0x40];
    nuvec_s floor_position; // 0x40
    u8 pad4c[0x68 - 0x4c];
    nuvec_s position; // 0x68
    u8 pad74[0x78 - 0x74];
    f32 pull_progress; // 0x78
    u8 pad7c[0x8e - 0x7c];
    u16 animation_frame; // 0x8e
    u8 pad90[0x94 - 0x90];
    u16 flags94; // 0x94
};

extern f32 g_unk0081dfe4;
extern u32 g_unk0093313c;
extern u32 g_unk00933130;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_PullLever(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    Unk00463730Lever *lever;
    GameObject_s *object;
    i32 instant = 0;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            WORLDINFO_s *name = (WORLDINFO_s *)NuStrIStr(args[i], "lever=");
            if (name != NULL) {
                GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, lever_gizmotype_id, (char *)name + 6);
                if (gizmo == NULL || gizmo->object == NULL) {
                    continue;
                }
                Unk00463730Lever *found = (Unk00463730Lever *)gizmo->object;
                process->action_data_3 = found;
                if (found->flags94 & 2) {
                    continue;
                }
                process->action_pos = found->floor_position;
                f32 h = GameShadow(0, &process->action_pos, 5.0f, -1);
                if (h != 2000000.0) {
                    process->action_pos.y = h;
                }
                AISysGetPathPos2((AISYS *)sys, &process->action_pos, &process->path_info, &process->action_pos,
                                 ((AIPACKET *)packet)->path_info.path, 0xff);
            } else if (NuStrICmp(args[i], "instant") == 0) {
                instant = 1;
            }
        }
    }
    lever = (Unk00463730Lever *)process->action_data_3;
    if (lever == NULL) {
        return 1;
    }
    if (instant != 0) {
        lever->flags94 |= 2;
        lever->animation_frame = 0x8000;
        lever->pull_progress = 0.6f;
        return 1;
    }
    if (packet == NULL || *(GameObject_s ***)((u8 *)packet + 0xd0) == NULL || (**(GameObject_s ***)((u8 *)packet + 0xd0)) == NULL) {
        return 1;
    }
    object = (**(GameObject_s ***)((u8 *)packet + 0xd0));
    AIMoveInstruction((AIPACKET *)packet, &process->action_pos, 0.0f, &process->path_info, 1, 0.0f);
    if ((object->flags1410 & 0x2000000) == 0) {
        if (FreePlay != 0) {
            process->action_timer -= time;
            if (process->action_timer < 0.0f) {
                process->action_timer = 0.5f;
                object->p112c->buttons_pressed |= g_unk0093313c;
            }
        }
    } else {
        f32 distance = NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c), &process->action_pos, NULL);
        if (distance < ai_moveradius * ai_moveradius) {
            *(nuvec_s **)((u8 *)packet + 0x1ec) = &lever->position;
            object->p112c->buttons_pressed |= g_unk00933130;
        }
    }
    return object->character_context == 0x4a && (void *)object->techno == lever;
}

struct AIAREA_s {          // size 0x40
    char name[0x10];       // 0x00
    nuvec_s position;      // 0x10
    f32 half_width;        // 0x1c
    f32 height;            // 0x20
    f32 half_depth;        // 0x24
    i16 rotation;          // 0x28
    u8 unknown_2a;         // 0x2a
    u8 game_flags;         // 0x2b
    u8 pad2c[0x38 - 0x2c]; // 0x2c
    AISYS_s *system;       // 0x38
    u8 pad3c[4];           // 0x3c
};

struct AILOCATOR_s {      // size 0x44
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[4];          // 0x40
};

struct AILOCATORSET_s {  // size 0x1c
    char name[0x10];     // 0x00
    i8 locator_count;    // 0x10
    u8 pad11[3];         // 0x11
    u8 *locator_entries; // 0x14
    u8 *assigned;        // 0x18
};
struct AILOCALMESSAGE_s;

// GIZPANEL view for Action_UsePanel.
struct Unk00463a00Panel {
    u8 pad0[0x50];
    nuvec_s position; // 0x50
    u8 pad5c[0x62 - 0x5c];
    u8 flags62; // 0x62, bit 1: output (used)
    u8 pad63;
    nuvec_s floor_position; // 0x64
};

extern i32 panel_gizmotype_id;
struct SwOther;
i32 GizPanel_CanUsePanel(GameObject_s *obj, SwOther *other);
extern u32 g_unk0093313c;
extern u32 g_unk00933130;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_UsePanel(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *object;
    Unk00463a00Panel *panel;
    if (packet == NULL || *(GameObject_s ***)((u8 *)packet + 0xd0) == NULL || (**(GameObject_s ***)((u8 *)packet + 0xd0)) == NULL) {
        return 1;
    }
    object = (**(GameObject_s ***)((u8 *)packet + 0xd0));
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            WORLDINFO_s *name = (WORLDINFO_s *)NuStrIStr(args[i], "name=");
            if (name == NULL) {
                continue;
            }
            GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, panel_gizmotype_id, (char *)name + 5);
            if (gizmo == NULL || gizmo->object == NULL) {
                continue;
            }
            Unk00463a00Panel *found = (Unk00463a00Panel *)gizmo->object;
            process->action_data_3 = found;
            if (found->flags62 & 2) {
                continue;
            }
            process->action_pos = found->floor_position;
            f32 h = GameShadow(0, &process->action_pos, 5.0f, -1);
            if (h != 2000000.0) {
                process->action_pos.y = h;
            }
            AISysGetPathPos2((AISYS *)sys, &process->action_pos, &process->path_info, &process->action_pos,
                             ((AIPACKET *)packet)->path_info.path, 0xff);
        }
    }
    panel = (Unk00463a00Panel *)process->action_data_3;
    if (panel == NULL || (panel->flags62 & 2)) {
        return 1;
    }
    AIMoveInstruction((AIPACKET *)packet, &process->action_pos, 0.0f, &process->path_info, 1, 0.0f);
    if (GizPanel_CanUsePanel(object, (SwOther *)panel) == 0) {
        if (FreePlay != 0) {
            process->action_timer -= time;
            if (process->action_timer < 0.0f) {
                process->action_timer = 0.5f;
                object->p112c->buttons_pressed |= g_unk0093313c;
            }
        }
    } else {
        f32 distance = NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c), &process->action_pos, NULL);
        if (distance < ai_moveradius * ai_moveradius) {
            *(nuvec_s **)((u8 *)packet + 0x1ec) = &panel->position;
            object->p112c->buttons_pressed |= g_unk00933130;
        }
    }
    return object->character_context == 0xb && object->techno == (TECHNO *)panel;
}

extern f32 g_unk009ca98c;
extern u32 g_unk0093313c;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_UseTechno(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || *(GameObject_s ***)((u8 *)packet + 0xd0) == 0 || (**(GameObject_s ***)((u8 *)packet + 0xd0)) == 0) {
        return 1;
    }
    GameObject_s *obj = (**(GameObject_s ***)((u8 *)packet + 0xd0));
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            WORLDINFO_s *s = (WORLDINFO_s *)NuStrIStr(args[i], "name=");
            if (s == 0) {
                continue;
            }
            GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, techno_gizmotype_id, (char *)s + 5);
            if (gizmo == 0 || gizmo->object == 0) {
                continue;
            }
            TECHNO *techno = (TECHNO *)gizmo->object;
            process->action_data_3 = techno;
            process->action_pos = techno->ground_position;
            f32 height = GameShadow(0, &process->action_pos, 5.0f, -1);
            if (height != 2000000.0) {
                process->action_pos.y = height;
            }
            AISysGetPathPos2((AISYS *)sys, &process->action_pos, &process->path_info, &process->action_pos,
                             ((AIPACKET *)packet)->path_info.path, 0xff);
        }
    }
    TECHNO *techno = (TECHNO *)process->action_data_3;
    if (techno == 0 || !techno->active || !techno->visible || techno->complete) {
        return 1;
    }
    AIMoveInstruction((AIPACKET *)packet, &process->action_pos, 0.0f, &process->path_info, 1, 0.0f);
    if (FUN_00599af0(obj) == 0) {
        if (FreePlay != 0) {
            process->action_timer -= time;
            if (process->action_timer < 0.0f) {
                process->action_timer = 0.5f;
                obj->p112c->buttons_pressed |= g_unk0093313c;
            }
        }
    } else {
        f32 dist = NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c), &process->action_pos, 0);
        if (dist < ai_moveradius * ai_moveradius) {
            *(nuvec_s **)((u8 *)packet + 0x1ec) = &techno->position;
            GameObjectSetCanUse((GAMEOBJECT *)obj, techno, 2, 1, 0.0f);
        }
    }
    return 0;
}
