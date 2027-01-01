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

struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AIPATHCNX_s;
struct AIPATHSYS_s;
struct AICREATURE_s;
struct AILOCATOR_s;
struct AILOCATORSET_s;
struct AIAREA_s;
struct AISYS;
struct AIPACKET;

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

struct AIPATHSYS_s;
struct AICREATURE_s;
struct GIZMOBLOWUP_s;
struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_s {
    u8 pad0[0x40];
    nuvec_s position; // 0x40
    u8 pad4c[0x58 - 0x4c];
    nuvec_s mid_position; // 0x58
    u8 pad64[0xa0 - 0x64];
    u32 flags; // 0xa0
    u8 pada4[0xa8 - 0xa4];
    u16 sa8; // 0xa8
    u8 padaa[0xb0 - 0xaa];
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    f32 fb4;                        // 0xb4
    u8 padb8[0x128 - 0xb8];
};

struct GIZMOBLOWUPTYPE_s {
    nuhspecial_s emit_specials[4]; // 0x00
    nuhspecial_s animated_special; // 0x30
    nuhspecial_s decal_special;    // 0x3c
    nuhspecial_s shadow_special;   // 0x48
    nuhspecial_s burst_special;    // 0x54
    u8 pad60[0x78 - 0x60];
    f32 f78;                   // 0x78
    u32 animation_flags;       // 0x7c
    i32 effect_flags;          // 0x80
    f32 f84;                   // 0x84
    f32 animation_start_frame; // 0x88
    f32 animation_end_frame;   // 0x8c
    f32 animation_base_frame;  // 0x90
    f32 f94;                   // 0x94
    f32 f98;                   // 0x98
    f32 f9c;                   // 0x9c
    u8 pada0[0xa4 - 0xa0];
    i16 particle_types[9];          // 0xa4
    u16 count;                      // 0xb6
    u8 anti_node_data[0xdc - 0xb8]; // 0xb8
    char name[0x20];                // 0xdc
    u8 bfc;                         // 0xfc
    u8 bfd;                         // 0xfd
    u8 bfe;                         // 0xfe
    i8 bff;                         // 0xff
    u8 b100;                        // 0x100
    u8 pad101[0x102 - 0x101];
    i16 sfx0; // 0x102
    i16 sfx1; // 0x104
    i8 b106;  // 0x106
    u8 pad107[0x10c - 0x107];
};

void FUN_004b75a0(GameObject_s *obj, GIZMOBLOWUP_s *blowup);

i32 FUN_00464390(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 maxrange = 0.0f;
    f32 best = 1e9f;
    nuvec_s d;
    if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->owner->obj;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "maxrange=");
            if (s != 0) {
                maxrange = AIParamToFloatEx((struct AIPACKET *)packet, (struct AISCRIPTPROCESS *)process, s + 9);
            }
        }
        if (maxrange > 0.0f) {
            best = maxrange * maxrange;
        }
        GIZMOBLOWUP_s *blowup = 0;
        for (i32 i = 0; i < WorldInfo_CurrentlyActive()->gizmo_blowup_count; i++) {
            if (((struct GIZMOBLOWUP_s *)WORLD->gizmo_blowups)[i].type->b106 != -1) {
                f32 dist = NuVecXZDistSqr(&((struct GIZMOBLOWUP_s *)WORLD->gizmo_blowups)[i].position, &obj->collision_position, &d);
                if (dist < best) {
                    best = dist;
                    blowup = &((struct GIZMOBLOWUP_s *)WORLD->gizmo_blowups)[i];
                }
            }
        }
        if (blowup != 0) {
            FUN_004b75a0(obj, blowup);
        }
    }
    return 1;
}

void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup, i32 immediate);
extern i32 g_playeritem_lb1x_960_550;

// from lb1 batman/aiactions_unk.cpp
i32 Action_PickUpItem(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 maxrange = 0.0f;
    f32 best = 1e9f;
    i32 release_blowup = 0;
    i32 instant = 0;
    i32 nearest = 0;
    GIZMOBLOWUP_s *cands[4];
    nuvec_s d;
    if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->owner->obj;
    if (flags != 0) {
        i32 ncand = 0;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "item=");
            if (s != 0) {
                if (ncand < 4) {
                    gizmo_s *gizmo = (struct gizmo_s *)GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, s + 5);
                    if (gizmo != 0) {
                        GIZMOBLOWUP_s *b = (GIZMOBLOWUP_s *)gizmo->object;
                        if ((b->sa8 & 4) && !(b->flags & 1) && (b->flags & 0x4000) && (b->flags & 0x800000) && !(b->flags & 0x20000000)) {
                            cands[ncand++] = b;
                        }
                    }
                }
            } else if (NuStrIStr(args[i], "nearest") != 0) {
                nearest = 1;
            } else if (NuStrICmp(args[i], "instant") == 0) {
                instant = 1;
            } else if (NuStrICmp(args[i], "release_blowup") == 0) {
                release_blowup = 1;
            } else if ((s = NuStrIStr(args[i], "maxrange=")) != 0) {
                maxrange = AIParamToFloatEx((struct AIPACKET *)packet, (struct AISCRIPTPROCESS *)process, s + 9);
            } else {
                packet->movement_instruction_parameter =
                    AIParamToFloatEx((struct AIPACKET *)packet, (struct AISCRIPTPROCESS *)process, args[i]);
            }
        }
        GIZMOBLOWUP_s *blowup = 0;
        if (nearest != 0) {
            if (maxrange > 0.0f) {
                best = maxrange * maxrange;
            }
            for (i32 i = 0; i < WorldInfo_CurrentlyActive()->gizmo_blowup_count; i++) {
                if ((((struct GIZMOBLOWUP_s *)WORLD->gizmo_blowups)[i].flags & 0x800000) &&
                    ((struct GIZMOBLOWUP_s *)WORLD->gizmo_blowups)[i].type->b106 != -1) {
                    f32 dist =
                        NuVecXZDistSqr(&((struct GIZMOBLOWUP_s *)WORLD->gizmo_blowups)[i].mid_position, &obj->collision_position, &d);
                    if (dist < best) {
                        best = dist;
                        blowup = &((struct GIZMOBLOWUP_s *)WORLD->gizmo_blowups)[i];
                    }
                }
            }
        } else {
            if (ncand != 0) {
                blowup = cands[qrand() / (0xffff / ncand + 1)];
            }
        }
        if (blowup != 0) {
            if (instant != 0) {
                SuperCarry_Start(obj, blowup, 1);
                return 1;
            }
            process->action_data_3 = blowup;
            process->action_pos = blowup->mid_position;
            f32 h = GameShadow((struct gameobject_s *)0, &process->action_pos, 5.0f, -1);
            if (h != 2000000.0 && process->action_pos.y < h) {
                process->action_pos.y = h;
            }
            AISysGetPathPos2((struct AISYS *)sys, &process->action_pos, (struct AIPATHINFO *)&(*(struct AIPATHINFO *)&process->path_info),
                             &process->action_pos, (*(struct AIPATHINFO *)&packet->path_info).path, 0xff);
            packet->movement_instruction_parameter += blowup->fb4;
        }
    }
    GIZMOBLOWUP_s *use = (GIZMOBLOWUP_s *)process->action_data_3;
    if (use != 0 && !(use->flags & 1) && (use->flags & 0x4000) && (use->flags & 0x800000) && !(use->flags & 0x20000000)) {
        AIMoveInstruction((struct AIPACKET *)packet, &process->action_pos, 0.0f,
                          (struct AIPATHINFO *)&(*(struct AIPATHINFO *)&process->path_info), 1, 0.0f);
        f32 dist = NuVecXZDistSqr(&packet->terrain_origin, &process->action_pos, 0);
        f32 r = packet->movement_instruction_parameter + ai_moveradius;
        if (dist < r * r) {
            SuperCarry_Start(obj, use, 0);
            if (release_blowup != 0) {
                if (obj->character_context == g_playeritem_lb1x_960_550 && obj->context_phase == 0 && ((void *)obj->techno) == use) {
                    obj->context_variant_flags |= 0x10000000;
                }
            }
        } else {
            return 0;
        }
    }
    return 1;
}

struct AIPATHSYS_s;
struct AICREATURE_s;

struct GRAPPLEROPEPOINT_s {
    nuvec_s pos; // 0x00
    u8 padc[0x24 - 0xc];
};
typedef struct GRAPPLEROPEPOINT_s GRAPPLEROPEPOINT;

struct GRAPPLE_s {
    char name[0x10];         // 0x00
    nuvec_s position;        // 0x10
    u8 has_terrain_platform; // 0x1c
    u8 b1d;                  // 0x1d

    union {
        u8 b1e; // 0x1e, the low byte of the flags

        struct {
            u16 active : 1;     // 0x1e
            u16 visible : 1;    // 0x1e bit 1
            u16 disabled : 1;   // 0x1e bit 2
            u16 reversed : 1;   // 0x1e bit 3
            u16 b4 : 1;         // 0x1e bit 4
            u16 no_special : 1; // 0x1e bit 5
            u16 b6 : 2;         // 0x1e bits 6-7
            u16 b8 : 8;         // 0x1f
        };
    }; // 0x1e

    u16 y_rotation;                  // 0x20
    u16 x_rotation;                  // 0x22
    nuvec_s ground_position;         // 0x24
    nuvec_s hook_position;           // 0x30
    nuvec_s shadow_probe_position;   // 0x3c
    u16 ground_x_rotation;           // 0x48
    u16 ground_z_rotation;           // 0x4a
    f32 f4c;                         // 0x4c
    f32 rope_length;                 // 0x50
    void *attached_object;           // 0x54
    f32 f58;                         // 0x58
    GRAPPLEROPEPOINT rope_points[6]; // 0x5c
    nuvec_s target_rope_points[6];   // 0x134
    nuhspecial_s display_special;    // 0x17c
    char name2[0x10];                // 0x188
    struct gizmo_s *gizmo;           // 0x198
};

extern u32 LEGO_AIPATHCNX_UNK8;
struct nupad_s;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};

// from lb1 batman/aiactions_unk.cpp
i32 Action_UseGrapple(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    AILOCATOR_s *locator = NULL;
    if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
        return 1;
    }
    GameObject_s *obj = packet->owner->obj;
    void *target;
    if (flags != 0 && (target = NULL, 0 < argc)) {
        i32 i = 0;
        do {
            WORLDINFO_s *s;
            if ((s = (WORLDINFO_s *)NuStrIStr(args[i], "name=")) != NULL) {
                gizmo_s *gizmo = (struct gizmo_s *)GizmoFindByName(WORLD->gizmo_sys, grapple_gizmotype_id, (char *)s + 5);
                void *object;
                if (gizmo != NULL && (object = gizmo->object) != NULL) {
                    process->action_data_3 = object;
                    target = object;
                }
            } else if ((s = (WORLDINFO_s *)NuStrIStr(args[i], "locator=")) != NULL) {
                locator = (struct AILOCATOR_s *)AIPathFindLocator((struct AISYS *)sys, (char *)s + 8);
            }
            i++;
        } while (i < argc);
        if (target != NULL) {
            if (locator != NULL) {
                (*(struct AIPATHINFO *)&process->path_info) = (*(struct AIPATHINFO *)&locator->path_info);
                process->action_pos = locator->position;
            } else {
                process->action_pos = ((GRAPPLE_s *)target)->ground_position;
                f32 height = GameShadow((struct gameobject_s *)0, &process->action_pos, 5.0f, -1);
                if (height != 2000000.0 && process->action_pos.y < height) {
                    process->action_pos.y = height;
                }
                AISysGetPathPos2((struct AISYS *)sys, &process->action_pos,
                                 (struct AIPATHINFO *)&(*(struct AIPATHINFO *)&process->path_info), &process->action_pos,
                                 (*(struct AIPATHINFO *)&packet->path_info).path, 0xff);
            }
        }
    }
    void *use = process->action_data_3;
    if (use != NULL) {
        u8 state = obj->character_context;
        if ((state == 0x46 || state == 0x6b || state == 0x6c) && ((void *)obj->techno) == use) {
            GameObjectSetCanUse((struct gameobject_s *)obj, use, 1, 0, 1.0f);
        } else {
            AIMoveInstruction((struct AIPACKET *)packet, &process->action_pos, 0.0f,
                              (struct AIPATHINFO *)&(*(struct AIPATHINFO *)&process->path_info), 1, 0.0f);
            if ((obj->capabilities & LEGO_AIPATHCNX_UNK8) == 0) {
                if (FreePlay != 0) {
                    f32 left = process->action_timer - time;
                    process->action_timer = left;
                    if (left < 0.0f) {
                        process->action_timer = 0.5f;
                        ((struct GAMEPAD_s *)obj->p112c)->buttons_pressed |= g_unk0093313c;
                    }
                }
            } else {
                if (process->action_data_1 != 0) {
                    if (obj->character_context != 0) {
                        process->action_data_1 = 0;
                    } else {
                        AIMoveInstruction((struct AIPACKET *)packet, &((GRAPPLE_s *)use)->ground_position, 0.0f,
                                          (struct AIPATHINFO *)&(*(struct AIPATHINFO *)&process->path_info), 7,
                                          packet->movement_instruction_parameter);
                        GameObjectSetCanUse((struct gameobject_s *)obj, use, 1, 0, 1.0f);
                    }
                    if (process->action_data_1 != 0) {
                        return 0;
                    }
                }
                f32 dist = NuVecXZDistSqr(&packet->terrain_origin, &process->action_pos, 0);
                if (dist < ai_moveradius) {
                    process->action_data_1 = 1;
                    ((struct GAMEPAD_s *)obj->p112c)->buttons_pressed |= GAMEPAD_JUMP;
                    AIMoveInstruction((struct AIPACKET *)packet, &((GRAPPLE_s *)use)->ground_position, 0.0f,
                                      (struct AIPATHINFO *)&(*(struct AIPATHINFO *)&process->path_info), 7,
                                      packet->movement_instruction_parameter);
                    GameObjectSetCanUse((struct gameobject_s *)obj, use, 1, 0, 1.0f);
                }
            }
        }
    } else {
        GameObjectSetCanUse((struct gameobject_s *)obj, 0, 1, 0, 1.0f);
    }
    return 0;
}
