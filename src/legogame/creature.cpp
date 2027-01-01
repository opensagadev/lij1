// legogame/creature.cpp: ported from saga-pc.
#include <new>
#include "gameapi/ai/aisys/gameaiscript.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/core/charconfig.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/transport/gizportal.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/minikits.h"
#include "legoapi/items/collect/shard.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/items/objects/grabber.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/customise.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/misc/buffers.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/supportall.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/batman_gameai.h"
#include "legogame/game.h"
#include "legogame/pcbatman.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nuwin32/d3dCore.h"
#include "nu2api/nuwin32/pcapi.h"
#include <string.h>
#include "legoapi/actions/character/transform.h"
#include "legoapi/actions/movement/carrying.h"
#include "legoapi/characters/motion/camera.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

typedef struct SPECIAL_LAYER_s {
    i16 *character_id;
    const char *name;
    u32 mask;
} SPECIAL_LAYER;

void Unk_InlineUser_0041a500(f32 *m, i32 a) {
    NuMtxRotateXInline(m, a);
}

void Unk_InlineUser_0041a600(f32 *m, i32 a) {
    NuMtxRotateYInline(m, a);
}

void Unk_InlineUser_0041a700(f32 *m, i32 a) {
    NuMtxRotateZInline(m, a);
}

// from lb1 legogame/unk_0041d1c0.cpp
i32 Unk0041a800(void) {
    return (*(i32 *)&characterbuffer_end) - (*(i32 *)&characterbuffer_base);
}

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    f32 anim_time;
    u8 padc[0x50 - 0xc];
    struct CHARACTERMODEL_s *p50;
    struct Unk_GameObject54 *p54;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    nuvec_s previous_velocity;
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s v98;
    u8 pada4[0x19c - 0xa4];
    nuvec_s lower_position;
    u8 pad1a8[0x1f8 - 0x1a8];

    union {
        u32 flags1f8;

        struct {
            u32 : 10;
            u32 creature : 1;
        };
    };

    union {
        struct {
            u8 b1fc;
            u8 pad1fd[0x218 - 0x1fd];
        };

        struct {
            u32 : 7;
            u32 player_active : 1;
            u32 ai_override_control : 1;
            u32 : 7;
            u32 b1fc_16 : 1;
        };
    };

    f32 previous_floor_height;
    f32 f21c;
    f32 water_height;
    f32 f224;
    u8 pad228[0x244 - 0x228];
    u16 pitch_angle;
    u16 movement_angle;
    u8 pad248[0x24c - 0x248];
    char b24c;
    i8 ground_flags;
    u8 previous_ground_flags;
    i8 ground_layer;
    i8 b250;
    i8 surface;
    u8 pad252[0x254 - 0x252];
    u8 b254;
    u8 pad255[0x257 - 0x255];
    char b257;
    u8 pad258[0x290 - 0x258];
    u32 u290;
    u8 pad294[0x3a4 - 0x294];
    nuvec_s movement_position;
    u8 pad3b0[0x3b4 - 0x3b0];
    i16 s3b4;
    i16 s3b6;
    i16 s3b8;
    u8 pad3ba[0x3cc - 0x3ba];
    u8 b3cc;
    u8 b3cd;
    u8 pad3ce[0x3cf - 0x3ce];
    u8 goal_speed_mode;
    u8 control_rotational;
    u8 pad3d1[0x3e8 - 0x3d1];
    struct AIPATH_s *path;
    u8 pad3ec[0x418 - 0x3ec];
    struct AIPATHNODE_s *path_target;
    u8 pad41c[0x424 - 0x41c];
    void *p424;
    void *p428;
    u8 pad42c[0x47c - 0x42c];
    struct nuvec_s *look_target;
    u32 : 3;
    u32 ai_following_formation : 1;
    u32 : 1;
    u32 b480_5 : 1;
    u32 b480_6 : 1;
    u32 : 2;
    u32 b480_9 : 1;
    u32 : 8;
    u32 zero_acceleration : 1;
    u32 ai_intermediate_target : 1;
    u8 pad484[0x490 - 0x484];
    u32 u490;
    u8 pad494[0x958 - 0x494];
    nuvec_s launch_origin;
    u8 pad964[0x980 - 0x964];
    f32 context_timer;
    u8 pad984[0x9a8 - 0x984];
    void *context_object;
    u8 pad9ac[0x9b6 - 0x9ac];
    u16 start_angle;
    u8 pad9b8[0x9ba - 0x9b8];
    i16 context_animation;
    u8 pad9bc[0x9c5 - 0x9bc];
    char character_context;
    u8 b9c6;
    u8 pad9c7[0x9d5 - 0x9c7];
    u8 : 1;
    u8 tag_disabled : 1;
    u8 pad9d6[0xb00 - 0x9d6];
    nulisthdr_s items;
    u8 padb08[0xb14 - 0xb08];
    nuvec_s hand_position;
    u8 padb20[0xb80 - 0xb20];
    numtx_s locator_matrices[20];
    u8 pad1080[0x1114 - 0x1080];
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x112c - 0x1118];
    struct SUIT_s *p112c;
    u8 pad1130[0x1198 - 0x1130];
    f32 f1198;
    f32 f119c;
    u8 pad11a0[0x11b0 - 0x11a0];
    f32 delayed_turn_timer;
    u8 pad11b4[0x121c - 0x11b4];
    f32 thrust_effect_scale;
    u8 pad1220[0x1280 - 0x1220];
    u16 movement_lean_angle;
    u8 pad1282[0x1288 - 0x1282];
    u32 flags1288;
    u32 flags1310;
    u8 thrust_noise[4];
    u8 pad1294[0x129d - 0x1294];
    u8 shield_hitpoints;
    u8 shield_state;
    u8 pad129f[0x12a8 - 0x129f];
    u8 raw_surface_id;
    u8 pad12a9[0x12e4 - 0x12a9];
    SPLINEPOS_s movement_spline_position;
    nuvec_s movement_spline_offset;
    f32 movement_spline_lateral_speed;
    u8 pad1314[0x132c - 0x1314];
    struct nuvec_s *context_target_position;
    u8 pad1330[0x1354 - 0x1330];
    f32 run_speed_override;
    f32 walk_speed_override;
    u8 pad135c[0x1370 - 0x135c];
    u32 : 29;
    u32 catch_up_forbidden : 1;

    union {
        u32 flags1374;

        struct {
            u32 : 8;
            u32 dont_move : 1;
            u32 : 5;
            u32 catch_up : 1;
            u32 : 10;
            u32 b1410_25 : 1;
        };
    };

    union {
        u32 flags1378;

        struct {
            u32 : 28;
            u32 b1414_28 : 1;
        };
    };

    u32 : 2;
    u32 can_move_when_deactivated : 1;
    u32 u1380;
    u8 pad1384[0x138c - 0x1384];
    u32 u138c;
    u8 pad1390[0x139c - 0x1390];
    f32 offscreen_time;
    u8 pad13a0[0x13b0 - 0x13a0];
    nuvec_s surface_normal;
    u8 pad13bc[0x14ac - 0x13bc];
    f32 f14ac;
    f32 flicker_time;
    u8 pad14b4[0x14dc - 0x14b4];
    void *p14dc;
    u8 pad14e0[0x14e8 - 0x14e0];
    u32 u14e8;
    u8 pad14ec[0x14f8 - 0x14ec];
    i16 terrain_contact_mask;
    u8 pad14fa[0x1506 - 0x14fa];
    u16 previous_movement_angle;
    u8 pad1508[0x1514 - 0x1508];
    i16 s1514;
    i16 excluded_platform_id;
    u8 pad1518[0x151e - 0x1518];
    u8 b151e;
    u8 reflection_enabled;
    u8 pad1520[0x1522 - 0x1520];
    u8 hitpoints;  // 0x1522
    i8 current_hp; // 0x1523
    u8 pad1524[0x152a - 0x1524];
    u8 b152a;
    u8 b152b;
    u8 b152c;
    u8 pad152d[0x1530 - 0x152d];
    struct AIPATHCNXHELPER_s *path_helper;
    f32 f1534;
    u8 pad1538[0x15b0 - 0x1538];
};

// from lb1 legogame/unk_005be5b0.cpp
void SetFlicker(GameObject_s *object, float duration) {
    object->flicker_time = duration;
    object->flags1310 &= ~0x1c0000;
}

void DeactivateGameObject(GAMEOBJECT *object) {
    if (object == NULL) {
        return;
    }
    if (object->player.rider != NULL) {
        if ((object->flags_1f8 & 0x4000) != 0) {
            ReleaseTakeOver(object, 1);
        } else {
            KillGameObject(object->player.rider, KILL_REASON_REMOVED, 0);
        }
    }
    object->flags_1fc_word &= ~APIOBJECT_FLAG_CHARACTER;
    if (object->ai_packet.creature_index != AIPACKET_NO_CREATURE &&
        AIScriptSetBaseScriptStateByName(&object->ai_packet.script_processor, "InActive") != 0) {
        object->ai_packet.reset_mode = AIPACKET_RESET_INACTIVE;
        WORLD->ai_sys->creatures[object->ai_packet.creature_index].activation_type = 2;
    } else {
        object->ai_packet.reset_mode = AIPACKET_RESET_DISABLED;
    }
}

void DeactivateCharacter(char *name) {
    struct gameobject_s *object;
    if (Mission_Active(NULL) != NULL || name == NULL) {
        return;
    }
    object = GetNamedGameObject(WORLD->ai_sys, name);
    if (object != NULL && (FreePlay == 0 || object->creature)) {
        DeactivateGameObject(object);
    }
}

void SetGameObjectCharacterData(GAMEOBJECT *object) {
    CHARACTERDATA *data = object->character_data;
    object->origin_scale = data->model_scale;
    object->collision_radius_unscaled = data->collision_radius;
    object->character_bottom = data->bottom;
    object->character_top = data->top;
    ScaleGameObject(object);
}

// from lb1 gameapi/unk_005c1280.cpp
void SetHitPoints(GameObject_s *obj, i32 hp) {
    obj->current_hp = (u8)hp;
    if ((i8)hp > (i32)(u32)obj->hitpoints) {
        obj->current_hp = obj->hitpoints;
    }
}

extern i32 g_unk00995718;
extern u32 g_unk00995628[8];
extern u8 g_unk009c5e68[8];

struct PlayerProgress_0041b100 {
    u32 coins;          // 0x00
    u16 attract_count;  // 0x04
    u8 active;          // 0x06
    u8 weapon_out;      // 0x07
    u8 hitpoints;       // 0x08
    u8 saved_hitpoints; // 0x09
    u8 jump_variant;    // 0x0a
    f32 powerup_time;   // 0x0c
    u32 unknown_10;     // 0x10
};

// from lb1 legogame/unk_0041d1c0.cpp
i32 FUN_0041b100(i32 count) {
    i32 n = 0;
    for (i32 i = 0; i < count; i++) {
        char *p = ((char **)Player)[i];
        if (p == 0) {
            continue;
        }
        if (g_unk00995718 == 1) {
            PlayerList[n] = *(u16 *)(((u8 *)FreePlayModelList) + i * 4);
        } else if (g_unk00995718 != 2) {
            PlayerList[n] = *(u16 *)(p + 0x150c);
        }
        PlayerProgress_0041b100 *r = &((PlayerProgress_0041b100 *)PlayerProgress)[n];
        r->active = (*(u32 *)(p + 0x1fc) >> 7) & 1;
        if (p[0x9c5] != 6 && p[0x1299] != 2 && ((*(u32 *)(p + 0x1288) & 0x40000) != 0 || p[0x1299] != 0)) {
            r->weapon_out = 1;
        } else {
            r->weapon_out = 0;
        }
        u32 *q = *(u32 **)(p + 0xb70);
        if (q) {
            r->coins = *q;
        } else {
            r->coins = 0;
        }
        r->jump_variant = p[0x1298] == 1;
        if (p[0x257] != 0) {
            r->hitpoints = p[0x1522];
            r->saved_hitpoints = 4;
        } else {
            r->hitpoints = p[0x1523];
            r->saved_hitpoints = p[0x129e];
        }
        r->unknown_10 = *(u32 *)(p + 0x14d8);
        r->attract_count = *(u16 *)(p + 0x1508);
        r->powerup_time = *(f32 *)(p + 0x123c);
        g_unk00995628[n] = *(u32 *)(p + 0x112c);
        u8 *t = *(u8 **)(p + 0x1134);
        if (t) {
            g_unk009c5e68[n] = *t;
        } else {
            g_unk009c5e68[n] = 0;
        }
        n++;
    }
    g_unk00995718 = 0;
    for (i32 j = n; j < 8; j++) {
        PlayerList[j] = 0xffff;
    }
    return n;
}

// from lb1 legogame/unk_0041d1c0.cpp
void FUN_0041b2c0(char *from, char *to) {
    *(u32 *)(to + 0x1114) = *(u32 *)(from + 0x1114);
    *(u32 *)(to + 0xb70) = *(u32 *)(from + 0xb70);
    *(u32 *)(to + 0xb74) = *(u32 *)(from + 0xb74);
    *(u32 *)(to + 0xb7c) = *(u32 *)(from + 0xb7c);
    *(u32 *)(to + 0x1130) = *(u32 *)(from + 0x1130);
    *(u32 *)(to + 0x1134) = *(u32 *)(from + 0x1134);
    *(u32 *)(to + 0x1118) = *(u32 *)(from + 0x1118);
    *(u8 *)(to + 0x1522) = *(u8 *)(from + 0x1522);
    *(u32 *)(to + 0x1328) = *(u32 *)(from + 0x1328);
    *(u32 *)(to + 0x1f8) = *(u32 *)(from + 0x1f8);
}

void ClearAICreatures() {
    i32 i;
    GAMEOBJECT *object = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags_1fc & APIOBJECT_FLAG_IN_USE) != 0 && object->creature) {
            FreeTorpedoPacket(&object->player.torpedo);
            RemoveGameObject(object, 1);
        }
    }
}

void StoreProgressAICharacter(LEVEL_PROGRESS *progress) {
    LEVEL_PROGRESS *saved = progress;
    GAMEOBJECT *object;
    i32 index;

    if (saved == NULL) {
        return;
    }
    object = Obj;
    saved->disabled_ai_object_mask[0] = 0;
    saved->disabled_ai_object_mask[1] = 0;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        if ((object->flags_1fc & APIOBJECT_FLAG_IN_USE) != 0 && object->creature &&
            object->ai_packet.reset_mode == AIPACKET_RESET_DISABLED) {
            u64 bit = (u64)1 << index;
            saved->disabled_ai_object_mask[0] |= (u32)bit;
            saved->disabled_ai_object_mask[1] |= (u32)(bit >> 32);
        }
    }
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

struct AIPATHSPECIALROUTE_s { // size 0x8
    u8 path_count;            // 0x0
    u8 pad01[3];
    AIPATH_s **paths; // 0x4
};

struct AIPATHSYS_s {                      // size 0x10
    u8 path_count;                        // 0x00
    u8 pad01;                             // 0x01
    u16 special_route_count;              // 0x02
    AIPATH_s **paths;                     // 0x04
    AIPATH_s *active_path;                // 0x08
    AIPATHSPECIALROUTE_s *special_routes; // 0x0c
};

struct AICREATURE_s {
    u8 pad0[0xa8 - 0x0];
};

struct AILOCATOR_s {      // size 0x44
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[4];          // 0x40
};

struct AILOCATORSET_s {
    u8 pad0[0x1c - 0x0];
};

struct AIAREA_s {
    u8 pad0[0x40 - 0x0];
};

struct Unk_AIPacketObj {
    GameObject_s *obj;            // 0x0
    struct AISCRIPTPROCESS_s *ai; // 0x4
    u8 pad8[0x25c - 0x8];
};

typedef Unk_AIPacketObj APIOBJECT_s;

struct AIROW_s {                  // size 0x38
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[2];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    };
};

struct AIGROUP_s {       // size 0x144
    APIOBJECT_s *leader; // 0x000
    i16 rotation_speed;  // 0x004
    u8 row_count;        // 0x006
    u8 member_count;     // 0x007
    u8 count_across;     // 0x008
    u8 pad09[3];
    APIOBJECT_s *members[16]; // 0x00c
    i32 member_is_alive;      // 0x04c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    };

    AIROW_s rows[4]; // 0x054
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

struct AISYS_s {                  // size 0x16a4
    void *storage;                // 0x00
    VARIPTR storage_end;          // 0x04
    VARIPTR storage_cursor;       // 0x08
    i32 storage_size;             // 0x0c
    u8 pad10[0x21c - 0x10];       // 0x10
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
    u8 pad1690[0x1698 - 0x1690];
    APIOBJECT_s *player_1; // 0x1698
    APIOBJECT_s *player_2; // 0x169c
    nugscn_s *scene;       // 0x16a0
};

struct World0041e4f0 {
    u8 gap0[0x2bc4 - 0x0];
    void *ai;
};

struct AIPACKET_s {
    u8 pad0[0x200 - 0x0];
};

// from lb1 legogame/unk_0041d1c0.cpp
void FUN_0041b480(char *obj) {
    void **slot = (void **)(obj + 0x290);
    void *p = *slot;
    if (p != 0) {
        if (*(unsigned *)(obj + 0x1fc) & 0x1000) {
            AIScriptProcessorInit((AISYS *)(((World0041e4f0 *)WORLD)->ai), (AIPACKET *)slot, (AISCRIPTPROCESS *)slot, 0, 0, 0, 0,
                                  (AISCRIPT *)p, (AISTATE *)(*(int *)((char *)p + 0x3c)));
        } else {
            AIScriptProcessorInit((AISYS *)(((World0041e4f0 *)WORLD)->ai), (AIPACKET *)slot, (AISCRIPTPROCESS *)slot, 0, 0, "InActive", 0,
                                  (AISCRIPT *)p, 0);
        }
        *(int *)(obj + 0x2f4) = 0;
    }
}

void ResetCharacterIdle(GAMEOBJECT *object, i32 mode, i32 animation) {
    CHARACTERANIM_CONFIG *info;
    i32 minimum;
    i32 maximum;
    if (animation == ACTION_THROW_WAIT) {
        return;
    }
    object->idle_animation = (i16)animation;
    object->idle_animation_time = 0.0f;
    minimum = 0;
    if (object->character_model->action_animations[(i16)animation] != NULL) {
        info = object->character_model->animation_configs[(i16)animation];
        minimum = info->minimum_repetitions;
    }
    if (minimum > 0) {
        maximum = info->maximum_repetitions;
        if (maximum > minimum) {
            minimum += qrand() / (0xffff / (maximum - minimum) + 1);
        }
        object->idle_animation_limit =
            AnimDuration(object->id, object->idle_animation, 0.0f, 0.0f, 0) * (f64)minimum - animduration_blendouttime;
    } else {
        object->idle_animation_limit = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 7.0 + 8.0);
    }
    if (mode > 0) {
        object->idle_total_time = 0.0f;
        if (mode > 1) {
            object->previous_idle_animation = -1;
        }
    }
}

template <class T> static inline T &At(void *base, int off);
extern "C" i32 newgamecam;
void Surface_Deflect(nuvec_s *a, nuvec_s *b, nuvec_s *out, i32 mode);
extern i32 g_unk009955fc;
void SpecialMove_Cancel(GameObject_s *obj);

struct Unk_GameObject54 {
    u8 pad0[0x24 - 0x0];
    struct Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

// from lb1 legogame/unk_0041d1c0.cpp
// KeepOnScreen
void FUN_0041bc10(GameObject_s *obj) {
    f32 previous_keep_time = At<f32>(obj, 0x11f8);
    i32 controlled = 0;
    i32 index;
    i32 two_players;
    i32 constrained;
    f32 push_distance;
    nuvec_s movement;
    At<f32>(obj, 0x11f8) = 0.0f;
    if (newgamecam != 0 || (At<u32>(obj, 0x1378) & 0x10000000) != 0) {
        return;
    }
    for (index = 0; index < 8; ++index) {
        char *controller = ((char **)Player)[index];
        if (controller != 0 && At<u8>(controller, 0x9c5) == 0x51 && At<char *>(controller, 0x9a8) != 0 &&
            At<void *>(At<char *>(controller, 0x9a8), 0xb4) == obj) {
            controlled = 1;
        }
    }
    if (!(At<u8>(obj, 0x1fc) & 0x80) && !controlled) {
        return;
    }
    if (At<u8>(obj, 0x257) != 0 || At<u8>(obj, 0x9c5) == 0x2b) {
        return;
    }
    if (!(At<u32>(obj, 0x1374) & 0x100000)) {
        return;
    }
    if (At<u8>(obj, 0x9c5) == 0xf || At<u8>(obj, 0x9c5) == 0x68 || At<u8>(obj, 0x9c5) == 0x47 || At<u8>(obj, 0x9c5) == 0x1f ||
        At<u8>(obj, 0x9c5) == 0x46 || At<u8>(obj, 0x9c5) == 0x6b || At<u8>(obj, 0x9c5) == 0x6c || At<u8>(obj, 0x9c5) == 0x51) {
        return;
    }
    if (MiniCutCam != 0 || GetMenuID() != -1) {
        return;
    }
    if (VehicleArea == 0) {
        if (obj == (GameObject_s *)((char **)Player)[0] && ((char **)Player)[1] != 0 &&
            (!(At<u8>(((char **)Player)[1], 0x1fc) & 0x80) || At<u8>(((char **)Player)[1], 0x9c5) == 0x2b)) {
            return;
        }
        if (obj == (GameObject_s *)((char **)Player)[1] && ((char **)Player)[0] != 0 &&
            (!(At<u8>(((char **)Player)[0], 0x1fc) & 0x80) || At<u8>(((char **)Player)[0], 0x9c5) == 0x2b)) {
            return;
        }
    }
    two_players = ((char **)Player)[0] != 0 && (At<u8>(((char **)Player)[0], 0x1fc) & 0x80) && ((char **)Player)[1] != 0 &&
                  (At<u8>(((char **)Player)[1], 0x1fc) & 0x80);
    push_distance = VehicleArea != 0 ? At<f32>(obj->p54->p24, 0x54) : At<f32>(obj->p54->p24, 0x58);
    movement = At<nuvec_s>(obj, 0x68);
    constrained = 0;
    if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane->point, &PlayPlane->normal, 0, 0.0f, 0)) {
        Surface_Deflect(&PlayPlane->normal, &movement, &movement, 0);
        movement.x += PlayPlane->normal.x * push_distance;
        movement.z += PlayPlane->normal.z * push_distance;
        constrained = 1;
    }
    if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[2].point, &PlayPlane[2].normal, 0, -At<f32>(obj, 0x1dc), 0)) {
        Surface_Deflect(&PlayPlane[2].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
        movement.x += PlayPlane[2].normal.x * push_distance;
        movement.z += PlayPlane[2].normal.z * push_distance;
        constrained = 1;
    } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[1].point, &PlayPlane[1].normal, 0, -At<f32>(obj, 0x1dc), 0)) {
        Surface_Deflect(&PlayPlane[1].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
        movement.x += PlayPlane[1].normal.x * push_distance;
        movement.z += PlayPlane[1].normal.z * push_distance;
        constrained = 1;
    }
    if (VehicleArea != 0 || g_unk009955fc == 0 || (two_players && abs(RotDiff(0, At<u16>(GameCam, 0x1f8))) > 0x2000)) {
        if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[4].point, &PlayPlane[4].normal, 0, -At<f32>(obj, 0x1e0), 0)) {
            index = At<f32>(GameCam, 0x114) <= 0.0f ? 0 : 5;
        } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[3].point, &PlayPlane[3].normal, 0, -At<f32>(obj, 0x1e0), 0)) {
            index = At<f32>(GameCam, 0x114) <= 0.0f ? 5 : 0;
        } else {
            index = -1;
        }
        if (index != -1) {
            Surface_Deflect(&PlayPlane[index].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
            movement.x += PlayPlane[index].normal.x * push_distance;
            movement.z += PlayPlane[index].normal.z * push_distance;
            constrained = 1;
        }
    }
    if (constrained) {
        At<f32>(obj, 0x200) = movement.x;
        At<f32>(obj, 0x208) = movement.z;
        At<f32>(obj, 0x11f8) = previous_keep_time + FRAMETIME;
        SpecialMove_Cancel(obj);
    } else {
        At<f32>(obj, 0x11f8) = 0.0f;
    }
}

struct CharAnimEnt41e930 {
    i32 f0;
    u32 flags;
};
struct SGO_Action_s;
extern SGO_Action_s *g_unk00942cb0;
void FUN_0041e790(char *obj, i32 arg);

// from lb1 legogame/unk_0041d1c0.cpp
// UpdateCharacterIdle; LB1 has no weapon-idle special case, 0x1598 holds the
// forced default idle (-1 when none).

struct Unk41f150Model {
    u8 pad00[0xc];
    void **animations; // 0x0c, indexed by animation
};

struct Unk41f150GameChar {
    u8 pad0[0x48 - 0x0];
    f32 stop_speed;
    u8 pad4c[0x50 - 0x4c];
    f32 tiptoe_speed;
    f32 walk_speed;
    f32 run_speed;
    u8 pad5c[0x64 - 0x5c];
    f32 hover_height;
    u8 pad68[0xd8 - 0x68];
    f32 banking;
    u8 paddc[0xf0 - 0xdc];

    union {
        u32 flags13c;

        struct {
            u32 flags13c_0 : 3;
            u32 no_tiptoe : 1;
            u32 flags13c_4 : 3;
            u32 dont_move : 1;
            u32 flags13c_8 : 24;
        };
    };

    u8 padf4[0xf8 - 0xf4];

    union {
        u32 flags144;

        struct {
            u32 flags144_0 : 3;
            u32 flag144_8 : 1;
            u32 flags144_4 : 28;
        };
    };

    u32 flags148_0 : 29;
    u32 on_rails : 1;
    u32 flags148_30 : 2;
};

struct Unk41f150CharData {
    u8 pad00[1];

    union {
        u32 model_flags; // 0x1

        struct {
            u32 model_flags_0 : 5;
            u32 protocol : 1;
            u32 model_flags_6 : 7;
            u32 vehicle : 1;
            u32 model_flags_14 : 18;
        };
    };

    u8 pad08[0x18 - 8];
    void (*move_fn)(GameObject_s *obj); // 0x18
    u8 pad1c[0x24 - 0x1c];
    Unk41f150GameChar *game_character; // 0x24
};

struct Unk4208f0PathNode {
    u8 pad00[0x2b];
    u8 runtime_flags; // 0x2b
    u8 pad2c[0x5c - 0x2c];
};

struct Unk4208f0Path {
    u8 pad00[0x7c];
    Unk4208f0PathNode *nodes; // 0x7c
};

struct Unk4208f0PathCnx {
    u32 traversal_flags; // 0x00
    u8 pad04[4];
    u32 original_traversal_flags; // 0x08
    u8 pad0c[4];
    u8 node_indices[2]; // 0x10
};
struct Unk41f150Obj;

struct Unk41f700Techno {
    u8 pad0[0x7f - 0x0];
    u8 target_mode;
    u8 pad80[0xb4 - 0x80];
    Unk41f150Obj *controlled_player;
};

struct Unk41f150Coins {
    u32 coins; // 0x00
    f32 scale; // 0x04
};

// MovePlayerSpline
// Fields of GameObject_s that FUN_0041c200 and MovePlayer use.
struct Unk41f700BoundPad {
    u8 pad00[0x92];
    u8 analog_left_x; // 0x92
    u8 analog_left_y; // 0x93
};

struct Unk41f150Pad {
    Unk41f700BoundPad *bound_pad; // 0x00
    u32 buttons_held;             // 0x04
    u32 buttons_pressed;          // 0x08
    u8 pad0c[0x25 - 0xc];
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    u8 pad40[0x54 - 0x40];
    void *operator_data;      // 0x54
    u16 previous_input_angle; // 0x58

    union {
        u16 flags5a; // 0x5a

        struct {
            u16 flags5a_0 : 3;
            u16 waggle : 1;
            u16 flags5a_4 : 2;
            u16 magnitude_changed : 1;
            u16 flags5a_7 : 9;
        };
    };

    u16 animation_input_angle; // 0x5c
};

struct Unk41f150SplinePos {
    void *spline; // 0x00
    u8 pad04[2];
    i8 looping; // 0x06
    u8 pad07[0x1c - 7];
    f32 along; // 0x1c
};

struct Unk41f150Obj {
    u8 pad0[0x8 - 0x0];
    u8 anim_packet[0x42 - 8];
    i16 requested_animation;
    u8 gap44[0x50 - 0x44];
    Unk41f150Model *character_model;
    Unk41f150CharData *character_data;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    nuvec_s previous_velocity;
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s initial_position;
    u8 gapa4[0xa8 - 0xa4];
    f32 origin_scale;
    f32 collision_radius;
    u8 gapb0[0x17c - 0xb0];
    f32 collision_min_y;
    u8 gap180[0x188 - 0x180];
    f32 collision_max_y;
    u8 gap18c[0x190 - 0x18c];
    nuvec_s upper_position;

    union {
        nuvec_s lower_position;

        struct {
            f32 lower_position_x;
            f32 lower_position_y;
        };
    };

    u8 gap1a8[0x1d8 - 0x1a8];
    f32 respawn_timer;
    f32 radius;
    f32 height;
    u8 gap1e4[0x1f8 - 0x1e4];

    union {
        u32 flags1f8;

        struct {
            u32 flags1f8_0 : 10;
            u32 creature : 1;
            u32 flags1f8_11 : 21;
        };
    };

    union {
        u32 flags1fc;

        struct {
            u32 flags1fc_0 : 7;
            u32 player_active : 1;
            u32 flag1fc_100 : 1;
            u32 flags1fc_9 : 7;
            u32 flag1fc_10000 : 1;
            u32 flags1fc_17 : 15;
        };

        struct {
            u32 : 3;
            u32 flag1fc_3 : 1;
            u32 flag1fc_4 : 1;
            u32 : 1;
            u32 flag1fc_6 : 1;
        };
    };

    f32 movement_direction_x;
    u8 gap204[0x208 - 0x204];
    f32 movement_direction_z;
    u8 gap20c[0x218 - 0x20c];
    f32 previous_floor_height;
    f32 floor_height;
    f32 water_height;
    u8 gap224[0x244 - 0x224];
    u16 pitch_angle;
    u16 movement_angle;
    u8 gap248[0x24a - 0x248];
    i16 supporting_platform_id;
    i8 player_index;
    u8 ground_flags;
    u8 previous_ground_flags;
    i8 ground_layer;
    u8 gap250[0x251 - 0x250];
    i8 floor_surface;
    u8 is_underwater;
    u8 water_intersects;
    u8 model_draw_result;
    u8 gap255[0x257 - 0x255];
    u8 dead;
    u8 gap258[0x3a4 - 0x258];
    nuvec_s ai_movement_position;
    u8 gap3b0[0x3cf - 0x3b0];
    u8 ai_goal_speed_mode;
    u8 ai_movement_stopped;
    u8 gap3d1[0x3e8 - 0x3d1];
    Unk4208f0Path *path;
    Unk4208f0PathCnx *path_connection;
    u8 path_direction;
    u8 gap3f1[0x3f6 - 0x3f1];
    u16 path_flags;
    u8 gap3f8[0x418 - 0x3f8];
    void *ai_path_target;
    u8 gap41c[0x47c - 0x41c];
    void *ai_movement_look_target;

    union {
        u32 ai_flags;

        struct {
            u32 ai_flags_0 : 3;
            u32 ai_following_formation : 1;
            u32 ai_flags_4 : 14;
            u32 ai_zero_acceleration : 1;
            u32 ai_intermediate_target : 1;
            u32 ai_flags_20 : 12;
        };
    };

    u8 gap484[0x8a8 - 0x484];
    nuvec_s contact_position;
    nuvec_s contact_normal;
    i8 contact_material[4];
    i32 i8c4;
    u8 gap8c8[0x958 - 0x8c8];
    nuvec_s context_position;
    u8 gap964[0x97c - 0x964];
    f32 f97c;
    f32 turn_braking;
    u8 pad984[0x9a8 - 0x984];
    Unk41f700Techno *techno;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 character_context;
    u8 pad9c6[0x9c7 - 0x9c6];
    u8 context_state;
    u8 action_movement_state;
    u8 pad9c9[0x9d5 - 0x9c9];
    u8 tag_flags_0 : 1;
    u8 tag_disabled : 1;
    u8 tag_flags_2 : 6;
    u8 pad9d6[0xb3c - 0x9d6];
    i16 sb54;
    u8 padb3e[0xb70 - 0xb3e];
    Unk41f150Coins *coin_packet;
    u8 padb74[0x1114 - 0xb74];
    Unk41f150Pad *pad;
    u8 pad1118[0x112c - 0x1118];
    u8 *p112c;
    u8 gap1130[0x1140 - 0x1130];
    void *takeover_source;
    u8 pad1144[0x1184 - 0x1144];
    Unk41f150Obj *p1184;
    i32 i1188;
    u8 pad118c[0x1198 - 0x118c];
    f32 shield_scale;
    u8 pad119c[0x11b0 - 0x119c];
    f32 delayed_turn_timer;
    u8 pad11b4[0x124c - 0x11b4];
    f32 f1280;
    u8 pad1250[0x1280 - 0x1250];
    u16 movement_lean_angle;
    u8 pad1282[0x1288 - 0x1282];
    u32 flags130c;
    u8 pad128c[0x1298 - 0x128c];
    u8 jump_variant_state;
    u8 pad1299[0x129e - 0x1299];
    u8 vehicle_secondary_hp;
    u8 pad129f[0x12e4 - 0x129f];
    Unk41f150SplinePos movement_spline_position;
    nuvec_s movement_spline_offset;
    f32 movement_spline_lateral_speed;
    u8 pad1314[0x132c - 0x1314];
    void *context_target_position;
    u8 pad1330[0x1354 - 0x1330];
    f32 run_speed_override;
    f32 walk_speed_override;
    u8 pad135c[0x1370 - 0x135c];

    union {
        u32 flags140c;

        struct {
            u32 portal_flags_0 : 29;
            u32 catch_up_forbidden : 1;
            u32 portal_flags_30 : 2;
        };
    };

    union {
        u32 flags_ef0;

        struct {
            u32 flags1410_0 : 8;
            u32 dont_move : 1;
            u32 flags1410_9 : 5;
            u32 catch_up : 1;
            u32 flags1410_15 : 17;
        };
    };

    union {
        u32 flags_ef4;

        struct {
            u32 flags1414_0 : 24;
            u32 flag1414_24 : 1;
            u32 flags1414_25 : 3;
            u32 flag1414_10000000 : 1;
            u32 flags1414_29 : 3;
        };
    };

    union {
        u32 flags1418;

        struct {
            u8 flags1418_0 : 2;
            u8 can_move_when_deactivated : 1;
            u8 flags1418_3 : 5;
        };

        struct {
            u32 : 14;
            u32 flag1418_14 : 1;
            u32 : 13;
            u32 flag1418_28 : 1;
        };
    };

    u8 pad1380[0x139c - 0x1380];
    f32 offscreen_time;
    char *doomed_escape_locator;
    u8 pad13a4[0x13b0 - 0x13a4];
    nuvec_s surface_normal;
    u8 pad13bc[0x13c8 - 0x13bc];
    f32 facing_direction[3];
    u8 pad13d4[0x1488 - 0x13d4];
    f32 character_bottom;
    f32 character_top;
    u8 pad1490[0x1498 - 0x1490];
    f32 f1498;
    f32 collision_y_scale;
    u8 pad14a0[0x14ac - 0x14a0];
    f32 reflection_height;
    f32 flicker_time;
    u8 pad14b4[0x14c8 - 0x14b4];
    f32 terrain_impact_speed;
    u8 pad14cc[0x14dc - 0x14cc];
    void *p14dc;
    u8 pad14e0[0x14f8 - 0x14e0];

    union {
        u16 lift_clear_state;
        u8 terrain_contact[2];
    };

    u8 pad14fa[0x1506 - 0x14fa];
    u16 previous_movement_angle;
    u8 pad1508[0x1514 - 0x1508];
    i16 terrain_platform_id;
    i16 excluded_platform_id;
    i16 platform_id;
    u8 pad151a[0x151c - 0x151a];
    u8 contact_count;
    u8 b151d;
    u8 movement_mode;
    u8 b151f;
    u8 pad1520[0x1523 - 0x1520];
    i8 current_hp;
    u8 pad1524[0x1550 - 0x1524];
    void *p15f4;
};

u16 SeekRot(u16 current, u16 target, f32 rate);
extern f32 g_unk0093690c;
f32 SeekValF(f32 current, f32 target, f32 rate);
extern f32 g_unk00936910;
f32 FUN_004b8940(GameObject_s *obj, f32 *out);
extern f32 g_unk0081dfe4;
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
extern f32 g_unk00936908;
extern f32 g_unk00936914;

struct Unk41f150Obj;

i32 MovePlayer_Rails(GameObject_s *obj);
extern i32 g_unk009cae58;
i32 GetUnk0093618c();
extern u32 g_unk0095f740;
extern u32 g_unk0095f744;
extern u32 g_unk00933148;
extern u32 g_unk0093314c;

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

extern f32 g_unk00a97bac[2];
extern f32 g_unk00a97b9c[2];
extern u16 g_unk00a96380[2];
extern f32 g_unk00a97b90[2];
extern u16 g_unk00a97b98[2];
extern f32 g_unk0095f780;

struct GAMEPAD_s {
    struct FRAME_PAD *bound_pad; // 0x0
    u32 buttons_held;            // 0x4
    u32 buttons_pressed;         // 0x8
    u8 padc[0x25 - 0xc];
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    u8 pad40[0x54 - 0x40];
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union {
        u16 runtime_flags;

        struct {
            u16 allocated : 1;
            u16 : 2;
            u16 waggle : 1;
            u16 : 12;
        };

        struct {
            u16 : 6;
            u16 magnitude_changed : 1;
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
    u8 pad5e[0x60 - 0x5e];
};

i32 GamePad_Waggle(GAMEPAD_s *pad);
struct PlayerObj005a2b30;
f32 FUN_005a2b30(PlayerObj005a2b30 *object);

template <class T> static inline T &At(void *base, int off) {
    return *(T *)((char *)base + off);
}

extern f32 g_unk0093af9c;
extern f32 g_unk00acb6b4[2];
extern u16 g_unk00acb6a0[2];
void ShoveSystemCheckGameObject(GameObject_s *game_object);
void FUN_004bc680(GameObject_s *go);
i32 Unk_004d5280(GameObject_s *obj);
i32 FUN_004bcae0(char *o);
void FUN_004ba1a0(GameObject_s *obj);
void FUN_004d1100(struct Unk4d1100Obj *object);
extern u32 GAMEPAD_LIFT;

void MovePlayer(GameObject_s *obj);

AREA_DATA *JEDI_ADATA = 0;
AREA_DATA *DOOKU_ADATA = 0;

i32 AnakinGreenSabre(GAMEOBJECT *object) {
    if (FreePlay == 0 && object->id == id_ANAKINPADAWAN && WORLD->area != NULL &&
        (WORLD->area == JEDI_ADATA || WORLD->area == DOOKU_ADATA)) {
        return 1;
    }
    return 0;
}

f32 ComplexShadowBase = 25.0f;

void ConfigureComplexShadow(GAMEOBJECT *object) {
    NUVEC direction;
    f32 distance;
    if (object != NULL) {
        direction.x = 65536.0f;
        direction.y = object->collision_position.y;
        direction.z = object->floor_height - 0.1f;
    } else {
        direction.x = 0.0f;
        direction.y = -ComplexShadowBase * 0.25;
        direction.z = 0.0f;
    }
    distance = VehicleArea != 0 ? 150.0f : 30.0f;
    NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

struct Unk426270Ent {
    i16 id;
    u8 flag;
    u8 pad3;
};

extern i32 g_unk00963c54;
extern i32 g_unk00a94750;
extern i32 g_unk00963fc4;
extern i32 g_unk00a9474c;

struct APICHARACTERMODELLIST_s {
    u8 pad0[0x4 - 0x0];
};

extern i32 g_unk0093693c;

typedef struct EXTRAMODEL_s {
    i16 *required; // model that must already be loaded (may be NULL)
    i32 type;      // GameCollection variant type (when list is NULL)
    i16 *list;     // -1 terminated model ids
} EXTRAMODEL;

void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count, EXTRAMODEL_s *extra, i16 *out, i32 max);
extern EXTRAMODEL *g_unk009363ac;

struct Unk426270Sc {
    u8 type;
    char pad1[3];
    char *name;
};

extern Unk426270Sc g_unk00938378[];

struct Unk426270Spec {
    u8 special[0xe];
    u8 found;
    u8 padf;
};

struct Unk426270Model {
    char pad0[3];
    u8 loaded;
};

extern i32 g_unk00936940;
void Unk_0061f120(i32 idx);

GAMEOBJECT *GetOtherActivePlayer(GAMEOBJECT *object) {
    GAMEOBJECT *other;
    if (object == Player[0]) {
        other = Player[1];
    } else if (object == Player[1]) {
        other = Player[0];
    } else {
        return NULL;
    }
    if (other != NULL && (other->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        return other;
    }
    return NULL;
}

extern u8 g_unk00909744[4];
extern u8 g_unk00909740[4];
extern u8 g_unk0090973c[4];

// from lb1 legogame/unk_0041d1c0.cpp
static void FUN_004229a0(char *obj) {
    *(u32 *)(obj + 0x14e8) = 0x81;
    *(u32 *)(obj + 0x14e8) |= 1 << g_unk00909744[qrand() / 21846];
    *(u32 *)(obj + 0x14e8) |= 1 << g_unk00909740[qrand() / 21846];
    *(u32 *)(obj + 0x14e8) |= 1 << g_unk0090973c[qrand() / 21846];
}

void Unk_InlineUser_004229a0(char *obj) {
    FUN_004229a0(obj);
}

static SPECIAL_LAYER SpecialLayer[16] = {
    {&ID_DEFAULTCHARACTER_B, "magnetic_boots", 0},      {&ID_DEFAULTCHARACTER_B, "scuba_gear", 0},
    {&ID_DEFAULTCHARACTER_B, "hack_pack", 0},           {&ID_DEFAULTCHARACTER_B, "vacuum_gun", 0},
    {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_green", 0}, {&ID_DEFAULTCHARACTER_B, "hires_limbs_green", 0},
    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_green", 0},  {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_white", 0},
    {&ID_DEFAULTCHARACTER_B, "hires_limbs_white", 0},   {&ID_DEFAULTCHARACTER_B, "lowres_limbs_white", 0},
    {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_grey", 0},  {&ID_DEFAULTCHARACTER_B, "hires_limbs_grey", 0},
    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_grey", 0},   {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_blue", 0},
    {&ID_DEFAULTCHARACTER_B, "hires_limbs_blue", 0},    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_blue", 0},
};

void FixUpLayers(void) {
    i32 model_index;
    i32 id;
    for (model_index = 0; model_index < apicharsys->loaded_model_count; ++model_index) {
        CHARACTER_MODEL_LAYERS *model = &apicharsys->models[model_index];
        PLAYERCHARACTERCONFIG *character = &GCDataList[model->model_id];
        i32 layer_index;
        for (layer_index = 0; layer_index < character->layer_count; ++layer_index) {
            character->layers[layer_index].hierarchy_layer_index =
                NuHGobjGetLayerIndex(character->layers[layer_index].name, model->hierarchy);
        }
    }

    for (model_index = 0; model_index < 16; ++model_index) {
        SpecialLayer[model_index].mask = 0;
        if (SpecialLayer[model_index].character_id != NULL) {
            id = *SpecialLayer[model_index].character_id;
            if (id != -1) {
                SpecialLayer[model_index].mask = 1u << LayerFromName(&GCDataList[id], SpecialLayer[model_index].name);
            }
        }
    }
}

struct Unk434040Obj {
    u8 gap0[0x9c3 - 0x0];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 id;
};
