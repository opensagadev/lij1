// legogame/unk_004fd090.cpp: the special moves, ported from lb1.
#include <new>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/legogame/game_types.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/numusic/numusic_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct ShopSrc;

extern LEVELDATA_s *LDataList;

struct UnkLevelMusic4f7920 {
    u8 pad0[0x130 - 0x0];
    i32 track1_alt, track1;
    i32 track2_alt, track2;
    i32 track20_alt, track20;
};

#define LEVELMUSIC(i) (((UnkLevelMusic4f7920 *)LDataList)[i])

f32 g_unk0091aaa4[3] = {0.8f, 1.2f, 1.5f};

struct PathNode00411d90 { // 0x5c
    char pad0[4];
    nuvec_s position;
    f32 radius;
    f32 radius_squared;
    f32 min_height;
    char pad1c[0x2a - 0x1c];
    u8 has_special;
    u8 runtime_flags;
    char pad2c[0x40 - 0x2c];
    char special_handle[0x5c - 0x40];
};

struct Path00411d90 {
    char pad0[0x18];
    u8 updated_node_bits[0x38 - 0x18];
    u8 inside_node_bits[0x7c - 0x38];
    PathNode00411d90 *nodes;
};

struct Connection00411d90 {
    u32 traversal_flags[4];
    u8 node_indices[4];
    char pad14[0x1c - 0x14];
    f32 horizontal_distance;
};

struct Packet00411d90 {
    char pad0[0x104];
    nuvec_s movement_destination;
    f32 movement_stopping_distance;
    char pad114[0x120 - 0x114];
    f32 mover_height;
    i16 inside_path_node;
    char pad126[0x139 - 0x126];
    u8 path_connection_state;
    char pad13a[0x158 - 0x13a];
    Path00411d90 *path;
    Connection00411d90 *connection;
    u8 direction;
    char pad161[0x166 - 0x161];
    u8 path_flags;
    char pad167;
    f32 path_distance;
    char pad16c[0x1ec - 0x16c];
    nuvec_s *movement_look_target;
    u32 flags;
    char pad1f4[0x1fc - 0x1f4];
    u32 capabilities;
};

struct Owner00412f80 {
    u8 gap0[0x418 - 0x0];
    char *node;
    u8 gap41c[0x958 - 0x41c];
    nuvec_s launch_origin;
    u8 gap964[0x9c5 - 0x964];
    u8 context;
};

struct Object00412f80 {
    Owner00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

typedef i32 (*PrepareSpecialMoveFn004fe170)(Packet00411d90 *, Object00412f80 *, i32);

struct PrepareSpecialMove00414670 {
    u32 capabilities;
    PrepareSpecialMoveFn004fe170 prepare;
};

extern f32 drop_back_in_timer;

// from lb1 legogame/unk_004117f0.cpp
// (StarWars_PreparingForSpecialMove)

// Mac: class VuVec (16 bytes, the display corners and axes).

#define LEVELMUSIC(i) (((UnkLevelMusic4f7920 *)LDataList)[i])

struct vufnt_s;
struct vufnt_s;

extern "C" i32 NuStrICmp(const char *a, const char *b);

#include "lb1/gameapi/gamepads_unk.h"

struct AIPATHCNX_s;

struct AIPATHNODE_s {
    char *name;                 // 0x00
    NUVEC position;             // 0x04
    f32 radius;                 // 0x10
    f32 radius_squared;         // 0x14
    f32 min_height;             // 0x18
    f32 min_height_offset;      // 0x1c
    f32 max_height;             // 0x20
    f32 max_height_offset;      // 0x24
    u8 connection_count;        // 0x28
    u8 flags;                   // 0x29
    u8 has_special;             // 0x2a
    u8 runtime_flags;           // 0x2b
    i16 path_flags;             // 0x2c
    u8 distance_cache_nodes[2]; // 0x2e
    u8 special_route_index;     // 0x30
    u8 pad31[0x34 - 0x31];
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

extern "C" void SetSpecialMove(GameObject_s *o, AIPATHNODE_s *target, AIPATHNODE_s *previous, u8 state);

extern "C" u32 GAMEPAD_JUMP;

struct AIPATHCNX_s {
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
    f32 extra_cost;                  // 0x24
};

struct AIPATHROUTE_s;
struct AIPATHNODELINK_s;

struct AIPATH_s {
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

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fd460(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0) {
        SetSpecialMove(owner, (struct AIPATHNODE_s *)owner->u418, 0, 0);
        owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
        owner->movement_stopping_distance = 0.0f;
    } else {
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_JUMP;
        object->collision_priority |= 0x4000;
    }
    return 1;
}

i32 FUN_00447e80(GameObject_s *object, AIPATHNODE_s *node, i32 tightrope, i32 (*callback)(GameObject_s *));

i32 FUN_004fd500(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHNODE_s *to = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    AIPATHNODE_s *from = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]];
    nuvec_s offset;
    f32 distance;
    if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x800) != 0) {
        offset.x = to->position.x - from->position.x;
        offset.y = 0.0f;
        offset.z = to->position.z - from->position.z;
        f32 radius = from->radius - packet->mover_height;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
        NuVecAdd(&packet->movement_destination, &from->position, &offset);
        packet->movement_stopping_distance = 0.0f;
        packet->movement_event_flags |= 0x800000;
        object->collision_priority |= 0x2000;
        return 1;
    }
    if (packet->pos14c.y >= to->min_height &&
        (distance = NuVecXZDistSqr(&object->position, &to->position, &offset)) >= to->radius_squared &&
        FUN_00447e80(owner, to, 0, 0) == 0) {
        packet->path_update_flag = 0;
        SetSpecialMove(owner, to, from, 0);
        ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_JUMP;
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_JUMP;
        packet->movement_destination = (*(AIPATHNODE_s **)packet->pad188)->position;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
    return 0;
}

i32 FUN_00447e80(GameObject_s *object, AIPATHNODE_s *node, i32 tightrope, i32 (*callback)(GameObject_s *));

extern "C" u32 GAMEPAD_SPECIAL;

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

i32 FUN_004fd710(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->f15d4 <= 0.0f) {
        AIPATHNODE_s *to = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if (owner->b9db != 0xf && owner->b9db != 0x47 && (owner->b9db != 0 || owner->b9df != 6)) {
            if (FUN_00447e80(owner, to, 0, 0) != 0) {
                return 1;
            }
            packet->movement_destination =
                packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
            packet->movement_stopping_distance = 0.0f;
            ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_SPECIAL;
            ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
            u32 capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
            if ((capabilities & 0x10) != 0) {
                GameObjectSetCanUse(owner, 0, 3, 1, 0.0f);
            } else if ((capabilities & 8) != 0) {
                GameObjectSetCanUse(owner, 0, 4, 1, 0.0f);
            }
            object->collision_priority |= 0x2000;
            return 1;
        }
        packet->movement_destination = to->position;
        packet->movement_stopping_distance = 0.0f;
        SetSpecialMove(owner, to, 0, 2);
        object->collision_priority |= 0x2000;
        return 1;
    }
    packet->movement_destination = object->position;
    packet->movement_stopping_distance = 0.0f;
    object->collision_priority |= 0x2000;
    return 1;
}

void ClearSpecialMove(GameObject_s *o);

i32 FUN_004fd940(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHNODE_s *node;
    switch ((i8)owner->b15cb) {
        case 0:
            if (owner->b9db == 0xf || owner->b9db == 0x47 || (owner->b9db == 0 && owner->b9df == 6)) {
                owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
                owner->movement_stopping_distance = 0.0f;
                object->collision_priority |= 0x4000;
                return 1;
            }
            owner->b15cb = 1;
            owner->f15d4 = 1.0f;
        case 1:
            node = (struct AIPATHNODE_s *)owner->u418;
            owner->movement_destination = node->position;
            owner->movement_stopping_distance = 0.0f;
            if (owner->s3b4 == node - owner->path->nodes || owner->f15d4 <= 0.0f) {
                ClearSpecialMove(owner);
                return 0;
            }
            object->collision_priority |= 0x4000;
            return 1;
    }
    return 0;
}

i32 FUN_00447e80(GameObject_s *object, AIPATHNODE_s *node, i32 tightrope, i32 (*callback)(GameObject_s *));
int FUN_005c81f0(GameObject_s *o);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fdaa0(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHCNX_s *connection = packet->path_info.connection;
    i32 from = connection->node_indices[packet->path_info.direction];
    i32 to = connection->node_indices[packet->path_info.direction == 0];
    AIPATHNODE_s *target = &packet->path_info.path->nodes[to];
    packet->movement_destination = packet->path_info.path->nodes[from].position;
    packet->movement_stopping_distance = 0.0f;
    if ((connection->traversal_flags[packet->path_info.direction] & 0x200) == 0 &&
        (packet->path_info.path->previous_inside_node_bits[to / 8] & (1 << (to % 8))) != 0) {
        if (FUN_00447e80(owner, target, 0, 0) != 0) {
            return 1;
        }
        packet->path_update_flag = 0;
    } else {
        if (packet->path_update_flag != 0 && FUN_00447e80(owner, target, 0, 0) != 0) {
            return 1;
        }
        switch (packet->path_update_flag) {
            case 0:
                if (FUN_005c81f0(owner) == 0) {
                    break;
                }
                packet->path_update_flag = 1;
            case 1:
                if (FUN_005c81f0(owner) != 0 &&
                    !(owner->collision_min.y > (*(f32 *)((char *)owner->techno + 0x34)) && owner->velocity.y > 0.0f)) {
                    break;
                }
                packet->path_update_flag = 2;
            case 2:
                packet->path_update_flag = 0;
                SetSpecialMove(owner, target, 0, 0);
                packet->movement_destination = target->position;
                packet->movement_stopping_distance = 0.0f;
                break;
        }
    }
    object->collision_priority |= 0x2000;
    return 1;
}

i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fdcc0(AIPACKET_s *packet, GameObject_s *object, i32 checks) {
    GameObject_s *owner = object->objptr;
    i32 current = owner->s3b4;
    i32 index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
    AIPATHNODE_s *destination = &packet->path_info.path->nodes[index];
    if (current == index || owner->b9db == 0x2b) {
        return 0;
    }
    if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x800) != 0) {
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_event_flags |= 0x800000;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
    if (FUN_00447e80(owner, destination, 0, 0) != 0) {
        return 1;
    }
    StartBigJump(owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
    SetSpecialMove(owner, destination, 0, 3);
    return 0;
}

void ClearSpecialMove(GameObject_s *o);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fde00(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0x1f) {
        owner->v958 = ((struct AIPATHNODE_s *)owner->u418)->position;
        object->collision_priority |= 0x4000;
        return 1;
    }
    ClearSpecialMove(owner);
    return 0;
}

struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x50 - 0x44];
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    i8 boost_locator;           // 0x19e
    i8 head_joint;              // 0x19f

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1a0

    i8 backpack_layers[4]; // 0x1a1
    u8 pad1a5[0x1c4 - 0x1a5];
    u8 wheel_pivot;     // 0x1c4
    u8 pad1c5;          // 0x1c5
    u8 phobias;         // 0x1c6
    u8 chatter_delay;   // 0x1c7
    i8 security_guard;  // 0x1c8
    i8 security_access; // 0x1c9
    i8 detonator_type;  // 0x1ca
    u8 layer_count;     // 0x1cb
};

struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fde60(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (((struct CHARACTERDATA *)owner->p54)->game_character->b13c & 0x40) {
        GameObject_s *participant = owner->p1158;
        if (participant != 0) {
            AIPATHNODE_s *destination =
                &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
            ReleaseTakeOver(participant, 1);
            StartBigJump(participant, &destination->position, 0, 0.5f, 1.0f, 0, 0);
            SetSpecialMove(participant, destination, 0, 3);
        }
        return 1;
    }
    return 0;
}

struct AIPATHNODE_s;
extern "C" f32 ai_moveradius;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fdf10(AIPACKET_s *packet, GameObject_s *object) {
    i32 far_index;
    if (packet->path_info.dist > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    AIPATHNODE_s *near_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index == 0]];
    AIPATHNODE_s *far_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index]];
    nuvec_s offset;
    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    f32 radius = near_node->radius - packet->mover_height;
    if (radius < 0.0f) {
        radius = 0.0f;
    }
    NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
    offset.x = packet->path_info.width;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, packet->path_info.connection->rotation);
    NuVecAdd(&packet->movement_destination, &packet->movement_destination, &offset);
    packet->movement_stopping_distance = 0.0f;
    f32 distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        AIPATHCNX_s *current = packet->path_info.connection;
        i32 reset = 0;
        if (packet->fallback_path_info.connection == current) {
            f32 edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (packet->fallback_path_info.dist < 1.0f - edge) {
                    reset = 1;
                }
            } else if (packet->fallback_path_info.dist > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_update_flag = 0;
        } else {
            if (packet->path_info.direction == far_index) {
                return 0;
            }
            switch (packet->path_update_flag) {
                case 0:
                    if (current->open == 0) {
                        packet->path_update_flag = 1;
                    }
                    break;
                case 1:
                    if (current->open != 0) {
                        SetSpecialMove(object->objptr, far_node, 0, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_update_flag = 0;
    }
    object->collision_priority |= 0x2000;
    return 1;
}

struct AISCRIPTPROCESS_s;

extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);

extern u32 g_unk00933128;
extern PrepareSpecialMove00414670 g_unk0091aac0[];

// from lb1 batman/unk_004117f0.cpp
i32 StarWars_PreparingForSpecialMove(AIPACKET_s *packet, GameObject_s *object, i32 checks) {
    GameObject_s *owner = object->objptr;
    u32 capabilities;
    PrepareSpecialMove00414670 *entry;

    if (owner->b9db == 0x5b) {
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= g_unk00933128;
    }
    if (packet->path_info.connection->traversal_flags[packet->path_info.direction] != 0 &&
        (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x40000000) == 0) {
        capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
        if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x8000) != 0 &&
            (((struct CHARACTERDATA *)owner->p54)->game_character->b13c & 0x40) == 0 && owner->takeover_target == 0 &&
            owner->b9db != 0x3c && (capabilities & 0xffff7fff) == 0) {
            AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)object->p4, "TakeOverJump");
            return 1;
        }
        if (capabilities != 0 && (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x98000000) == 0) {
            for (entry = g_unk0091aac0; entry->prepare != 0; ++entry) {
                if ((entry->capabilities & capabilities) != 0) {
                    if (entry->prepare((Packet00411d90 *)packet, (Object00412f80 *)object, checks) != 0) {
                        return 1;
                    }
                    break;
                }
            }
        } else {
            packet->movement_destination = object->position;
            packet->movement_stopping_distance = 0.0f;
            object->collision_priority |= 0x2000;
            return 1;
        }
    }
    if ((packet->movement_event_flags & 0x20000000) != 0 && !owner->tag_disabled && drop_back_in_timer > 0.0f &&
        (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0xd8000000) == 0) {
        FUN_00447e80(owner, &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]], 0,
                     0);
    }
    return 0;
}

extern i16 id_snake;

void SetPathCapabilities(GameObject_s *object) {
    CHARACTERDATA *character = (struct CHARACTERDATA *)object->p54;
    object->capabilities = character->ai_path_capabilities | 0x20180040;
    if ((object->flags1f8 & 1) != 0) {
        object->capabilities |= 0x100;
    } else if ((object->flags1f8 & 4) == 0) {
        object->capabilities |= 0x80;
    }
    if (((i32 *)object->p50->p0c)[6] != 0) {
        object->capabilities |= 1;
    }
    if ((character->model_flags & 0x200000) == 0 && (character->model_flags & 8) != 0) {
        object->capabilities |= 0x1000;
    }
    if ((character->model_flags & 8) != 0) {
        object->capabilities |= 3;
    }
    if ((character->game_character->flags13c & 0x400000) != 0) {
        object->capabilities |= 0x23;
    }
    if ((character->model_flags & 0x40000) != 0) {
        object->capabilities |= 0x10;
    }
    if ((character->model_flags & 0x40) != 0) {
        object->capabilities |= 0x4004;
    }
    if ((character->model_flags & 0x100000) != 0) {
        object->capabilities |= 8;
    }
    if ((character->model_flags & 0x2000) != 0) {
        object->capabilities |= 0x10000;
    }
    if ((character->model_flags & 0x88) != 0 || (character->game_character->flags13c & 0x40) != 0) {
        object->capabilities |= 0x8000;
    }
    if (object->b24c != -1) {
        object->capabilities |= 0x20000;
    }
    if (object->type15b0 == id_snake) {
        object->capabilities |= 0x4000;
    }
}

i32 StarWars_PreparingForSpecialMove(AIPACKET_s *packet, GameObject_s *object, i32 checks);
i32 StarWars_MidSpecialMove(void *system, void *packet, GameObject_s *object);
extern "C" void SetUnk00ad78b0(void *fn);
extern "C" void SetUnk00ad78b4(void *fn);

extern u32 LEGO_AIPATHCNX_JUMP;
extern u32 LEGO_AIPATHCNX_R2D2GLIDE;
extern "C" u32 LEGO_AIPATHCNX_FORGOODIES;
extern "C" u32 LEGO_AIPATHCNX_FORBADDIES;
extern u32 g_aiMask;
extern u32 LEGO_AIPATHCNX_DONTTOGGLE;
extern u32 LEGO_AIPATHCNX_FULLTERRAIN;
extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;
extern u32 LEGO_AIPATHCNX_REQUIRESPERMISSION;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
extern "C" u32 LEGO_AIPATHCNX_JUMP_NOW;
extern "C" u32 LEGO_AIPATHCNX_DONT_JUMP_NOW;

void StarWars_InitSpecialMoves(void) {
    LEGO_AIPATHCNX_JUMP = 1;
    LEGO_AIPATHCNX_R2D2GLIDE = 4;
    LEGO_AIPATHCNX_FORGOODIES = 0x80;
    LEGO_AIPATHCNX_FORBADDIES = 0x100;
    g_aiMask = 0x40000;
    LEGO_AIPATHCNX_DONTTOGGLE = 0x80000;
    LEGO_AIPATHCNX_FULLTERRAIN = 0x100000;
    LEGO_AIPATHCNX_BIGJUMP = 0x1000;
    LEGO_AIPATHCNX_REQUIRESPERMISSION = 0x2000;
    LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x200;
    LEGO_AIPATHCNX_JUMP_NOW = 0x400;
    LEGO_AIPATHCNX_DONT_JUMP_NOW = 0x800;
    SetUnk00ad78b0(StarWars_PreparingForSpecialMove);
    SetUnk00ad78b4(StarWars_MidSpecialMove);
}

typedef i32 (*MidSpecialMoveFn004fe360)(void *system, void *packet, GameObject_s *object);

i32 FUN_004fd0c0(struct AISYS_s *, struct AIPACKET_s *, struct GameObject_s *);

MidSpecialMoveFn004fe360 g_unk0091aab0[4] = {(MidSpecialMoveFn004fe360)FUN_004fd0c0, FUN_004fd460, FUN_004fd940, FUN_004fde00};

enum AIJUMP_STATE {
    AIJUMP_NONE,
    AIJUMP_APPROACH,
    AIJUMP_BACK_UP,
    AIJUMP_RUN_UP,
    AIJUMP_TAKE_OFF,
    AIJUMP_JUMP,
};

i32 FUN_004fe880(struct AIPACKET_s *, struct GameObject_s *, i32);
i32 FUN_004fd500(Packet00411d90 *, Object00412f80 *, i32);

PrepareSpecialMove00414670 g_unk0091aac0[8] = {
    {35, (PrepareSpecialMoveFn004fe170)FUN_004fe880},         {4, FUN_004fd500},
    {24, (PrepareSpecialMoveFn004fe170)FUN_004fd710},         {64, (PrepareSpecialMoveFn004fe170)FUN_004fdaa0},
    {4096, (PrepareSpecialMoveFn004fe170)FUN_004fdcc0},       {0x8000, (PrepareSpecialMoveFn004fe170)FUN_004fde60},
    {0x20000000, (PrepareSpecialMoveFn004fe170)FUN_004fdf10}, {0}};

extern "C" f32 FRAMETIME;

// from lb1 batman/unk_004117f0.cpp
i32 StarWars_MidSpecialMove(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    owner->f15d4 -= FRAMETIME;
    if (owner->u418 != 0) {
        if (FUN_00447e80(owner, (struct AIPATHNODE_s *)owner->u418, 0, 0) != 0) {
            ClearSpecialMove(owner);
        } else {
            MidSpecialMoveFn004fe360 function = g_unk0091aab0[(i8)owner->b15ca];
            if (function != 0) {
                return function(system, packet, object);
            }
        }
    }
    return 0;
}

u32 AIPathParseStarWarsFlag(char *name) {
    if (NuStrICmp(name, "DBLJUMP") == 0) {
        return 2;
    }
    if (NuStrICmp(name, "R2D2GLIDE") == 0) {
        return 4;
    }
    if (NuStrICmp(name, "ZIPUP") == 0) {
        return 8;
    }
    if (NuStrICmp(name, "USEHATCH") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "JARJARJUMP") == 0) {
        return 0x20;
    }
    if (NuStrICmp(name, "HOVERTUBE") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "SWAMP") == 0) {
        return 0x4000;
    }
    if (NuStrICmp(name, "TAKEOVER") == 0) {
        return 0x8000;
    }
    if (NuStrICmp(name, "VEHICLE") == 0) {
        return 0x10000;
    }
    if (NuStrICmp(name, "PARTY") == 0) {
        return 0x20000;
    }
    if (NuStrICmp(name, "FORGOODIES") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "FORBADDIES") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "OBSTACLE") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "JUMP_NOW") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "DONT_JUMP_NOW") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "BLOCKAGE") == 0) {
        return 0x40000;
    }
    if (NuStrICmp(name, "JUMP") == 0) {
        return 1;
    }
    if (NuStrICmp(name, "DONTTOGGLE") == 0) {
        return 0x80000;
    }
    if (NuStrICmp(name, "FULLTERRAIN") == 0) {
        return 0x100000;
    }
    return 0;
}

// from lb1 legogame/unk_004f6ca0.cpp
void Unk_004ff1c0(void) {
}

extern f32 jump_stuck_time;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *player;
extern u32 g_unk00933128;

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fe880(AIPACKET_s *packet, GameObject_s *object, i32 checks) {
    i32 index;
    GameObject_s *owner;
    u32 flags;
    i32 destination_index = 0;
    AIPATHNODE_s *source = 0;
    AIPATHNODE_s *destination = 0;
    nuvec_s offset;
    AIPATHCNX_s *connection;
    f32 distance;
    f32 radius;
    i32 ready = 0;
    f32 jump_distance;
    GameObject_s *other;

    owner = object->objptr;
    if ((owner->flags1414 & 0x40000000) != 0) {
        return FUN_004fdcc0(packet, object, checks);
    }
    flags = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
    if (packet->path_info.flags & 1) {
        source = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]];
        destination_index = packet->path_info.connection->node_indices[packet->path_info.direction == 0];
        destination = &packet->path_info.path->nodes[destination_index];
        distance = NuVecXZDistSqr(&object->position, &destination->position, &offset);
        if (!(distance < destination->radius_squared)) {
            if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x200) == 0 &&
                packet->inside_path_node != destination_index &&
                (packet->path_info.path->previous_inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                if (FUN_00447e80(owner, destination, 0, 0) != 0) {
                    return 1;
                }
                packet->path_update_flag = AIJUMP_APPROACH;
            } else if (packet->path_update_flag == AIJUMP_NONE) {
                distance = packet->path_info.dist * packet->path_info.connection->horizontal_distance;
                packet->path_update_flag = AIJUMP_APPROACH;
                if (packet->path_info.direction != 0) {
                    if (distance < source->radius) {
                        packet->path_update_flag = AIJUMP_NONE;
                    }
                } else if (distance > packet->path_info.connection->horizontal_distance - destination->radius) {
                    packet->path_update_flag = AIJUMP_NONE;
                }
            }
        } else {
            packet->path_update_flag = AIJUMP_NONE;
        }
    } else {
        packet->path_update_flag = AIJUMP_NONE;
    }
    if (packet->path_update_flag != AIJUMP_NONE) {
        offset.x = destination->position.x - source->position.x;
        offset.y = 0.0f;
        offset.z = destination->position.z - source->position.z;
        radius = source->radius;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
        NuVecAdd(&packet->movement_destination, &source->position, &offset);
        distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
        if (checks != 0 && (distance < ai_moveradius * ai_moveradius || owner->respawn_timer > jump_stuck_time || owner->b9db == 0x44)) {
            ready = 1;
            packet->movement_destination = object->position;
        }
        packet->movement_stopping_distance = 0.0f;
        if (flags & 0x20) {
            jump_distance = g_unk0091aaa4[2];
        } else if (flags & 2) {
            jump_distance = g_unk0091aaa4[1];
        } else {
            jump_distance = g_unk0091aaa4[0];
        }
        if (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x800) {
            packet->movement_event_flags |= 0x800000;
            packet->path_update_flag = AIJUMP_APPROACH;
        }
        switch (packet->path_update_flag) {
            case AIJUMP_APPROACH:
                if (ready != 0) {
                    u32 traversal = packet->path_info.connection->traversal_flags[packet->path_info.direction];
                    if ((traversal & 0x200) == 0 && packet->inside_path_node != destination_index &&
                        (packet->path_info.path->previous_inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                        if (FUN_00447e80(owner, destination, 0, 0) != 0) {
                            return 1;
                        }
                    } else if ((traversal & 0x800) == 0) {
                        if ((traversal & 0x400) != 0 || ((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
                            NuSpecialCompare(&source->special_handle, &destination->special_handle) != 0) {
                            packet->path_update_flag = AIJUMP_TAKE_OFF;
                        } else {
                            packet->path_update_flag = AIJUMP_BACK_UP;
                        }
                    }
                }
                break;
            case AIJUMP_BACK_UP:
                if (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x400) {
                    packet->path_update_flag = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist(&object->position, &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius > jump_distance) {
                        packet->path_update_flag = AIJUMP_RUN_UP;
                        if ((destination->runtime_flags & 2) == 0) {
                            owner->f1350 = distance;
                        } else {
                            owner->f1350 = 0.0f;
                        }
                    }
                }
                break;
            case AIJUMP_RUN_UP:
                if (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x400) {
                    packet->path_update_flag = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist(&object->position, &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius < jump_distance) {
                        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0) {
                            owner->f1350 = 0.0f;
                        }
                        if (distance > owner->f1350) {
                            packet->path_update_flag = AIJUMP_TAKE_OFF;
                            owner->f1350 = 0.0f;
                        } else {
                            owner->f1350 = distance;
                        }
                    }
                }
                break;
            case AIJUMP_TAKE_OFF:
                if (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x22) {
                    if (owner->f11c4 <= 0.0f) {
                        packet->path_update_flag = AIJUMP_JUMP;
                        owner->flags140c |= 0x4000;
                    }
                    break;
                }
                packet->path_update_flag = AIJUMP_JUMP;
                owner->flags140c &= ~0x4000;
            case AIJUMP_JUMP:
                if (FUN_00447e80(owner, destination, 0, 0) != 0) {
                    return 1;
                }
                connection = packet->path_info.connection;
                if ((connection->traversal_flags[packet->path_info.direction] & 0x200) == 0) {
                    other = Obj;
                    for (index = 0; index < HIGHGAMEOBJECT; ++index, other++) {
                        if ((other->flags1fc & 1) == 0 || other == owner || (other->flags1fc & 0x1000) == 0 || other->b257 != 0) {
                            continue;
                        }
                        if (other != player && other->path_connection == connection && other->u418 == 0 &&
                            other->path_update_flag < packet->path_update_flag) {
                            continue;
                        }
                        if (owner->collision_min.y > destination->position.y + 0.5 * ai_moveradius) {
                            if (other->collision_min.y > destination->position.y + 0.5 * ai_moveradius) {
                                continue;
                            }
                        } else if (destination->position.y - 0.5 * ai_moveradius > owner->collision_min.y &&
                                   destination->position.y - 0.5 * ai_moveradius > other->collision_min.y) {
                            continue;
                        }
                        radius = other->mover_height + other->mover_height + packet->mover_height;
                        offset.x = other->position.x - destination->position.x;
                        if (!(offset.x < radius && offset.x > -radius)) {
                            continue;
                        }
                        offset.z = other->position.z - destination->position.z;
                        if (!(offset.z < radius && offset.x > -radius) || !(other->collision_max.y >= destination->position.y) ||
                            !(other->collision_min.y <= destination->position.y + owner->scaled_height)) {
                            continue;
                        }
                        distance = offset.x * offset.x + offset.z * offset.z;
                        if (!(distance < radius * radius)) {
                            continue;
                        }
                        packet->path_update_flag = AIJUMP_APPROACH;
                        object->collision_priority |= 0x2000;
                        return 1;
                    }
                }
                SetSpecialMove(owner, destination, 0, 1);
                owner->p112c->buttons_pressed |= g_unk00933128;
                break;
        }
        object->collision_priority |= 0x2000;
        return 1;
    }
    return 0;
}

struct AISYS_s;
struct TERRAIN_SET;

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
void AIPathNodeUpdatePos(AISYS_s *context, AIPATH_s *path, AIPATHNODE_s *node);

extern "C" TERRAIN_SET *CurTerr;

struct TERRPLATFORM_004fd0c0 { // size 0x6c
    u8 pad0[0x4a];
    i16 instance; // 0x4a
    u8 pad4c[0x6c - 0x4c];
};

struct TERRAIN_SET {
    u8 pad0[0x68];
    TERRPLATFORM_004fd0c0 *platforms; // 0x68
};

struct APIOBJECT_004fd0c0 {
    u8 pad0[0x1d8];
    f32 respawn_timer; // 0x1d8
};

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004fd0c0(AISYS_s *system, AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    u32 capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
    AIPATHNODE_s *destination =
        &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    nuvec_s *look = &owner->v153c;
    i32 skip_inside;

    NuVecSub(look, &destination->position,
             &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position);
    NuVecNorm(look, look);
    NuVecAdd(look, look, &destination->position);
    packet->look_target = look;
    AIPATHNODE_s *node = (AIPATHNODE_s *)owner->u418;
    if (node->has_special != 0 && (node->runtime_flags & 2) != 0) {
        AIPATH_s *path = owner->path;
        skip_inside = 1;
        if (path != NULL) {
            i32 index = node - path->nodes;
            if ((path->updated_node_bits[index / 8] & (1 << (index % 8))) == 0) {
                AIPathNodeUpdatePos(system, owner->path, (AIPATHNODE_s *)owner->u418);
            }
        }
        if (owner->b24d != 0 && owner->supporting_platform_id != -1 && CurTerr != NULL &&
            NuSpecialGetInstanceix(&((AIPATHNODE_s *)owner->u418)->special_handle) ==
                CurTerr->platforms[owner->supporting_platform_id].instance) {
            skip_inside = 0;
        }
    } else {
        skip_inside = 0;
    }
    if (((APIOBJECT_004fd0c0 *)object)->respawn_timer > 2.0f ||
        (skip_inside == 0 && owner->s3b4 == (AIPATHNODE_s *)owner->u418 - owner->path->nodes)) {
        ClearSpecialMove(owner);
    } else if (owner->b9db != 0 && (owner->position.y < ((AIPATHNODE_s *)owner->u418)->min_height ||
                                    (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x80000000) != 0 ||
                                    ((capabilities & 0x40) != 0 && owner->b24d != 0))) {
        ClearSpecialMove(owner);
    }
    if (owner->u418 != 0) {
        if ((capabilities & 0x40) == 0) {
            if ((capabilities & 4) != 0) {
                if (packet->pos14c.y >= destination->min_height) {
                    ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_JUMP;
                    if (owner->b131c == 0 || owner->b131c == 3) {
                        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_JUMP;
                    }
                }
            } else if ((owner->flags140c & 0x4000) != 0 && owner->velocity.y < 0.0f) {
                ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_JUMP;
                owner->flags140c &= ~0x4000;
            }
        }
        owner->movement_destination = ((AIPATHNODE_s *)owner->u418)->position;
        owner->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x4000;
        return 1;
    }
    return 0;
}

#include "lb1/gameapi/fade_unk.h"

struct vufnt_s;
struct WORLDINFO_s;

extern "C" {
    extern f32 FRAMETIME;
    extern WORLDINFO_s *WORLD;
    extern nucamera_s *pNuCam;
    extern i32 readpads_always;
    extern i32 NOSOUND;
    extern i32 INTROTEXT_ID;
    extern i32 CUTSTOPGAME;
    void NuSound3Update(void);
    vufnt_s *Text_IsFontLoaded(void);
    void IntroText_Draw(f32 alpha);
}

// How long a start-up screen stays: two fades, the hold and the gap after it.
