// legogame/creature_004239a0.cpp: ported from saga-pc.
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
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void ResetPlayer(GAMEOBJECT *object, i32 reset_moves, NUVEC *position, i32 snap_to_surface);

extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
    i32 i;
    NUVEC offset = {0.0f, 0.0f, 0.2f};
    for (i = 0; i < PLAYERCOUNT; i++) {
        NUVEC position = {x, y, z};
        NuVecAdd(&position, &position, &offset);
        ResetPlayer(Player[i], 1, &position, 1);
        NuVecRotateY(&offset, &offset, 0x2000);
    }
}

struct Unk427de0Path {
    u32 d[7];
};

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

struct CharSysView2 {
    char pad0[0x10];
    i32 count;
    char pad14[4];
    char *chars;
};

struct Unk_AIPacketObj {
    u8 pad0[0x25c - 0x0];
};

typedef Unk_AIPacketObj APIOBJECT_s;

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

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    f32 anim_time;
    u8 padc[0x50 - 0xc];
    struct CHARACTERMODEL_s *p50;
    CHARACTERDATA *p54;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s v98;
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s last_safe_position;
    u8 pad1c0[0x1fc - 0x1c0];
    u32 flags1fc;
    u8 pad200[0x230 - 0x200];
    f32 view_distance;
    f32 hear_distance;
    f32 max_view_height;
    f32 min_view_height;
    u8 pad240[0x246 - 0x240];
    u16 movement_angle;
    u8 pad248[0x24d - 0x248];
    i8 ground_flags;
    u8 pad24e[0x257 - 0x24e];
    char b257;
    u8 pad258[0x290 - 0x258];

    union {
        struct {
            u32 u290;
            u8 pad294[0x394 - 0x294];
            nuvec_s movement_destination;
            f32 movement_stopping_distance;
            u8 pad3a4[0x3b4 - 0x3a4];
            i16 s3b4;
            u8 pad3b6[0x3c8 - 0x3b6];
        };

        u8 process290[312];
    };

    u8 b3c8;
    u8 pad3c9[0x3cc - 0x3c9];
    u8 b3cc;
    u8 b3cd;
    u8 b3ce;
    u8 pad3cf[0x3d4 - 0x3cf];
    struct AIGROUP_s *group; // 0x3d4
    u8 group_member_index;
    u8 group_column;
    u8 group_row;
    u8 pad3db[0x3e8 - 0x3db];
    AIPATHINFO path_info;
    u8 pad404[0x418 - 0x404];
    struct AIPATHNODE_s *path_target;
    u8 pad41c[0x444 - 0x41c];
    void *respawn_locator;
    u8 pad448[0x480 - 0x448];
    u32 flags480;
    u8 pad484[0x490 - 0x484];
    u32 u490;
    i32 respawn_count;
    u8 pad498[0x980 - 0x498];
    f32 context_timer;
    u8 pad984[0x9ba - 0x984];
    i16 context_animation;
    u8 pad9bc[0x9c5 - 0x9bc];
    char character_context;
    u8 pad9c6[0x9e0 - 0x9c6];
    char mini_anim_packet[280];
    u8 padaf8[0x112c - 0xaf8];
    struct SUIT_s *p112c;
    u8 pad1130[0x1134 - 0x1130];
    struct TORPEDOPACKET_s *torpedo;
    u8 pad1138[0x1144 - 0x1138];
    struct GameObject_s *last_takeover;
    u8 pad1148[0x118c - 0x1148];
    f32 ground_contact_grace_timer;
    u8 pad1190[0x11a4 - 0x1190];
    f32 weapon_scale;
    u8 pad11a8[0x11c8 - 0x11a8];
    f32 f11c8;
    u8 pad11cc[0x11f4 - 0x11cc];
    f32 f11f4;
    u8 pad11f8[0x1258 - 0x11f8];
    nuvec_s reset_velocity;
    u8 pad1264[0x1280 - 0x1264];
    u16 movement_lean_angle;
    u8 pad1282[0x1288 - 0x1282];
    u32 flags1288;
    u8 pad128c[0x1299 - 0x128c];
    u8 weapon_scale_state;
    u8 pad129a[0x129d - 0x129a];
    u8 shield_hitpoints;
    u8 shield_state;
    u8 pad129f[0x1364 - 0x129f];
    f32 f1364;
    f32 f1368;
    u8 pad136c[0x1374 - 0x136c];
    u32 flags1374;
    u32 flags1378;
    u8 pad137c[0x138c - 0x137c];
    u32 u138c;
    u8 pad1390[0x13a0 - 0x1390];
    struct AILOCATOR_s *doomed_escape_locator;
    u8 pad13a4[0x13c8 - 0x13a4];
    nuvec_s facing_direction;
    u8 pad13d4[0x1490 - 0x13d4];
    f32 f1490;
    u8 pad1494[0x14e4 - 0x1494];
    u8 b14e4;
    u8 pad14e5[0x14e8 - 0x14e5];
    u32 u14e8;
    u8 pad14ec[0x150c - 0x14ec];
    i16 character_id;
    u8 pad150e[0x1522 - 0x150e];
    u8 hitpoints;
    i8 current_hp;
    u8 pad1524[0x152a - 0x1524];
    u8 b152a;
    u8 b152b;
    u8 pad152c[0x152e - 0x152c];
    i16 safe_platform_id;
    u8 pad1530[0x1534 - 0x1530];
    f32 f1534;
    u8 pad1538[0x1560 - 0x1538];
    nuvec_s saved_position;
    u8 pad156c[0x1598 - 0x156c];
    i16 idle_anim;
    u8 pad159a[0x15b0 - 0x159a];
};

extern i32 g_unk00966620;
void DestroySnakeBody(GameObject_s *object);
char *Unk_FindItemByIds(i32 id);

struct Unk428c70Bits {
    u32 lo : 14;
    u32 b14 : 1;
    u32 hi : 17;
};

void FUN_004c51e0(struct Unk4c51e0 *p);
void InitPartyCharacterScript(struct Unk432480Obj *obj, i32 flag);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop, u64 mask, i32 e);
void FUN_005f52c0(GameObject_s *object, i32 current);

struct Unk427de0Flags {
    u32 lo : 25;
    u32 b25 : 1;
    u32 hi : 6;
};

void FUN_0041e0c0(char *object);

struct ANIMPACKET_s {
    u8 pad0[0x48 - 0x0];
};

void FUN_00484090(GameObject_s *object);
void FUN_0040e910(GameObject_s *object);

struct Unk427de0F1fc {
    u32 lo : 13;
    u32 b13 : 1;
    u32 hi : 18;
};

struct MINIANIMPACKET_s {
    u8 pad0[0x24 - 0x0];
};

i32 FUN_005df9d0(char *obj, i32 flag);
extern i16 id_CIVVY;
void FUN_00426d10(char *obj);
void FUN_00426c50(char *obj);
void InitCreatureModelFlags(GameObject_s *obj);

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
    u8 pad0[0x20 - 0x0];
    nuvec_s position;
    i32 y_rotation;
    AIPATHINFO path_info; // 0x30
    i32 flags;
    u8 pad50[0x52 - 0x50];
    i16 variant;
    u8 pad54[0x55 - 0x54];
    u8 count_across;
    u8 set;
    u8 pad57[0x5c - 0x57];
    f32 x_spacing;
    f32 z_spacing;
    u8 pad64[0x94 - 0x64];
    f32 view_distance;
    f32 hear_distance;
    f32 max_view_height;
    f32 min_view_height;
    u8 pada4[0xa8 - 0xa4];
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
struct PLAYERITEMTYPE_s;
void FUN_004b8eb0(GameObject_s *obj);
void FUN_004d9290(GameObject_s *o_);
#define OF(T, p, o) (*(T *)((char *)(p) + (o)))
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop, u64 mask, i32 e);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

struct PLAYERITEM_s {
    u8 pad0[0x28 - 0x0];
};

struct GIZMOBLOWUP_s {
    u8 pad0[0x128 - 0x0];
};

PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, GIZMOBLOWUP_s *blowup, i32 held, i32 current, i32 def, f32 f);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);

struct AIPACKET_s {
    u8 pad0[0x144 - 0x0];
    struct AIGROUP_s *group; // 0x144
    u8 pad148[0x200 - 0x148];
};

struct CHARACTERMODEL_s {
    u8 pad0[0xc - 0x0];
    void **animations;
    u8 pad10[0x6c - 0x10];
};

struct Unk4283a0PathInfo {
    u32 d[7];
};

void ResetAICreature(GAMEOBJECT *object, AISYS *system);

void ResetAICreatures(AISYS *system) {
    GAMEOBJECT *object;
    AICREATURE *creature;
    i32 index;
    if (system == NULL || (system->reset_flags & 1) != 0) {
        return;
    }
    system->reset_flags |= 1;
    object = Obj;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || !object->creature) {
            continue;
        }
        object->flags_1fc_word &= ~APIOBJECT_FLAG_CHARACTER;
        if (WORLD->level_progress != NULL && (((u64)1 << index) & WORLD->level_progress->disabled_ai_objects) != 0) {
            object->dead = 1;
        } else {
            creature = &system->creatures[object->ai_packet.creature_index];
            object->ai_packet.respawn_count = 0;
            object->ai_packet.reset_mode = AIPACKET_RESET_INACTIVE;
            AIScriptProcessorInit(WORLD->ai_sys, &object->ai_packet, &object->ai_packet.script_processor, creature, creature->script_name,
                                  "InActive", 1, NULL, NULL);
            if (object->ai_packet.script_processor.state != NULL && object->ai_packet.script_processor.state->name != NULL &&
                NuStrICmp(object->ai_packet.script_processor.state->name, "InActive") == 0) {
                creature->activation_type = 2;
            }
            if (creature->activation_type != 0) {
                continue;
            }
            if (Game.difficulty >= creature->activation_difficulty) {
                if (creature->count > 1 && creature->start_stagger > 0.0f && object->ai_packet.group_member_index != 0) {
                    object->ai_packet.spawn_delay = (f32)object->ai_packet.group_member_index * creature->start_stagger;
                    object->ai_packet.reset_mode = AIPACKET_RESET_STAGGERED;
                } else {
                    ResetAICreature(object, system);
                }
                continue;
            }
        }
        object->ai_packet.reset_mode = AIPACKET_RESET_DISABLED;
    }
}

struct GAMEPAD_s {
    u8 pad0[0x60 - 0x0];
};

GAMEPAD_s *GamePad_Allocate(void);
void Unk4c51b0_Clear(struct Unk4c51b0 *p);
void FUN_0041db30(GameObject_s *obj, void *unused);
void FUN_00423780(char *obj, i32 a);
void FUN_00613220(void *position, void *lighting, void *rtl);
void FUN_005f1380(char *o);

struct Unk429ab0Bits {
    u32 lo : 11;
    u32 b11 : 1;
    u32 mid : 17;
    u32 b29 : 1;
    u32 hi : 2;
};

void FUN_005e1ed0(struct Unk5e1ed0 *p, nuvec_s *out_);
void FUN_005adeb0(char *object, nuvec_s *out);
void FUN_00606d60(struct CamPosView *p, nuvec_s *out_);
f32 FUN_0042e480(struct Unk42e480 *o);
struct JObj;
void FUN_004be180(JObj *object, numtx_s *m);
void FUN_00669ec0(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern u16 id_POLICECHOPPERBOSS;
extern i32 g_unk00aca580;

i32 DrawGameObjectsProcess(void);
