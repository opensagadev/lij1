// legogame/gameaiscript.cpp: ported from saga-pc.
#define _CRT_SECURE_NO_DEPRECATE
#include "gameapi/ai/aisys/gameaiscript.h"
#include "gameapi/part.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/actions/combat/hits.h"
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

struct GameObject_s;
struct AIPATHCNX_s;
struct AIPATHSYS_s;
struct AICREATURE_s;
struct AILOCATORSET_s;
struct AIAREA_s;

struct AILOCATOR_s {      // size 0x44
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[4];          // 0x40
};

struct Unk_AIPacketObj {
    GameObject_s *obj; // 0x0
    u8 pad4[0x80 - 0x4];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x25c - 0x8c];
};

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

struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;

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

struct AIPACKET_s {
    u8 pad0[0xa8 - 0x0];

    union {
        char *locator_name;
        struct AILOCATOR_s *locator;
    }; // 0xa8

    u8 padac[0xd0 - 0xac];
    Unk_AIPacketObj *pd0; // 0xd0
    u8 padd4[0x1f0 - 0xd4];
    u32 flags; // 0x1f0
    u8 pad1f4[0x200 - 0x1f4];
};

struct GameObject_s {
    u8 pad0[0x5a - 0x0];
    u16 movement_facing_angle;
    u8 pad5c[0x80 - 0x5c];
    nuvec_s v80; // 0x80
    u8 pad8c[0x15b0 - 0x8c];
};

struct CameraCutMtx_s {
    u8 pad0[0x30];
    nuvec_s translation; // 0x30
};

struct GIZMOBLOWUP_s {
    union {
        numtx_s matrix; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    }; // 0x00

    nuvec_s initial_position; // 0x40
    nuvec_s screen_pos;       // 0x4c
    nuvec_s mid_position;     // 0x58
    nuvec_s bounds_min;       // 0x64
    nuvec_s bounds_max;       // 0x70
    nuvec_s decal_offset;     // 0x7c
    nuvec_s f88;              // 0x88
    nuvec_s shadow_offset;    // 0x94

    union {
        struct {
            u32 blown_up : 1;     // 0xa0
            u32 punched : 1;      // 0xa0 bit 1
            u32 bits2 : 12;       // 0xa0 bits 2-13
            u32 visible : 1;      // 0xa0 bit 14
            u32 b15 : 1;          // 0xa0 bit 15
            u32 b16 : 1;          // 0xa0 bit 16
            u32 b17 : 1;          // 0xa0 bit 17
            u32 b18 : 1;          // 0xa0 bit 18
            u32 b19 : 1;          // 0xa0 bit 19
            u32 anim_playing : 1; // 0xa0 bit 20
            u32 b21 : 1;          // 0xa0 bit 21
            u32 b22 : 1;          // 0xa0 bit 22
            u32 activated : 1;    // 0xa0 bit 23
            u32 b24 : 1;          // 0xa0 bit 24
            u32 bits25 : 3;       // 0xa0 bits 25-27
            u32 secondary : 1;    // 0xa0 bit 28
            u32 b29 : 1;          // 0xa0 bit 29
            u32 bits30 : 2;       // 0xa0 bits 30-31
        };

        u32 flags;       // 0xa0
        u8 output_flags; // 0xa0, bit 0: already blown up
    }; // 0xa0

    u32 draw_flags;                 // 0xa4
    u16 sa8;                        // 0xa8
    u16 saa;                        // 0xaa
    i32 score;                      // 0xac
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    f32 fb4;                        // 0xb4
    f32 fb8;                        // 0xb8
    f32 fbc;                        // 0xbc
    f32 fc0;                        // 0xc0
    f32 fc4;                        // 0xc4
    f32 fc8;                        // 0xc8
    f32 decal_scale;                // 0xcc
    f32 fd0;                        // 0xd0
    f32 fd4;                        // 0xd4
    f32 respawn_timer;              // 0xd8
    f32 fdc;                        // 0xdc
    f32 reflect_y;                  // 0xe0
    void *antinode;                 // 0xe4
    u16 decal_rot_x;                // 0xe8
    u16 decal_rot_y;                // 0xea
    u16 decal_rot_z;                // 0xec
    u16 shadow_rot_x;               // 0xee
    u16 shadow_rot_y;               // 0xf0
    u16 shadow_rot_z;               // 0xf2
    u16 rot_x;                      // 0xf4
    u16 rot_y;                      // 0xf6
    u16 rot_z;                      // 0xf8
    u16 pickup_x_rotation;          // 0xfa
    u16 pickup_y_rotation;          // 0xfc
    char name[0x10];                // 0xfe
    i16 platform_id;                // 0x10e
    i16 platform_id2;               // 0x110
    u8 pad112[0x118 - 0x112];
    u8 b118;         // 0x118
    i8 score_mult;   // 0x119
    u8 b11a;         // 0x11a
    u8 b11b;         // 0x11b
    i8 b11c;         // 0x11c
    u8 b11d;         // 0x11d
    i8 throw_spin_x; // 0x11e

    union {
        struct {
            u16 b122_0 : 1;         // 0x122
            u16 transform_type : 2; // 0x122 bits 1-2
            u16 b122_3 : 1;         // 0x122 bit 3
            u16 b122_4 : 1;         // 0x122 bit 4
            u16 b122_5 : 1;         // 0x122 bit 5
            u16 b122_6 : 1;         // 0x122 bit 6
            u16 b122_7 : 1;         // 0x122 bit 7
            u16 b122_8 : 1;         // 0x122 bit 8
            u16 b122_9 : 1;         // 0x122 bit 9
            u16 b122_10 : 1;        // 0x122 bit 10
        };

        u16 b122; // 0x122
    }; // 0x11f

    u8 b121; // 0x121
    u16 torpedo_type : 3;
    f32 scale; // 0x124
};

struct GameObject_s;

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

/* AISYS PC callbacks. */

/* AISYS callback family: seven-argument callbacks. */
extern "C" i32 TagCharacter(GAMEOBJECT *, GAMEOBJECT *, i32);
extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;
u32 LEGO_AIPATHCNX_REQUIRESPERMISSION = 0;
u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0;
u32 LEGO_AIPATHCNX_JUMP_NOW = 0;
u32 LEGO_AIPATHCNX_DONT_JUMP_NOW = 0;

GAMEOBJECT *GetNamedGameObject(void *sys, char *name) {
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

static u32 ParseAIPathCnxFlag(char *name) {
    u32 flag;
    if (StartupGameFlag0 != 0) {
        flag = AIPathParseIndyFlag(name);
    } else if (StartupGameFlag1 != 0) {
        flag = AIPathParseStarWarsFlag(name);
    } else {
        flag = AIPathParseBatmanFlag(name);
    }
    if (flag != 0) {
        return flag;
    }
    if (NuStrICmp(name, "BLOCK") == 0) {
        return 0x80000000;
    }
    if (NuStrICmp(name, "BIGJUMP") == 0) {
        return LEGO_AIPATHCNX_BIGJUMP;
    }
    if (NuStrICmp(name, "REQUIRESPERMISSION") == 0) {
        return LEGO_AIPATHCNX_REQUIRESPERMISSION;
    }
    if (NuStrICmp(name, "NO_DESTINATION_CHECK") == 0) {
        return LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
    }
    return 0;
}

extern "C" i32 Action_CanHitForceObjects(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                         f32 param_6) {
    i32 index;
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    object->portal_flags |= APIOBJECT_CAN_HIT_FORCE_OBJECTS;
    if (param_4 != 0) {
        for (index = 0; index < param_4; ++index) {
            if (NuStrICmp(params[index], "FALSE") == 0) {
                object->portal_flags &= ~APIOBJECT_CAN_HIT_FORCE_OBJECTS;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_AlwaysBackFlip(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    object->portal_flags |= APIOBJECT_ALWAYS_BACK_FLIP;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->portal_flags &= ~APIOBJECT_ALWAYS_BACK_FLIP;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_PlayerSpeederHack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags,
                                        f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    GAMEOBJECT *object = packet->owner->objptr;
    object->flags_ef8_word |= APIOBJECT_PLAYER_SPEEDER_HACK;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                object->flags_ef8_word &= ~APIOBJECT_PLAYER_SPEEDER_HACK;
            }
        }
    }
    return 1;
}

i32 Action_SetAnimSpeedMul(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 num_params, i32 first_time,
                           f32 elapsed) {
    GAMEOBJECT *object;
    f32 multiplier;
    f32 minimum;
    f32 maximum;
    f32 product;
    char *value;
    i32 index;

    multiplier = 1.0f;
    minimum = 0.0f;
    maximum = 1000000000.0f;
    if (packet != NULL && packet->owner != NULL && ((APIOBJECT *)packet->owner)->owner != NULL) {
        object = ((APIOBJECT *)packet->owner)->owner;
        if (num_params != 0) {
            for (index = 0; index < num_params; index++) {
                value = NuStrIStr(params[index], "value=");
                if (value != NULL) {
                    object->animation_speed_multiplier = AIParamToFloat(processor, value + 6);
                } else if ((value = NuStrIStr(params[index], "multiply_by=")) != NULL) {
                    multiplier = AIParamToFloat(processor, value + 12);
                } else if ((value = NuStrIStr(params[index], "max=")) != NULL) {
                    maximum = AIParamToFloat(processor, value + 4);
                } else if ((value = NuStrIStr(params[index], "min=")) != NULL) {
                    minimum = AIParamToFloat(processor, value + 4);
                }
            }
            if (multiplier != 1.0f) {
                product = object->animation_speed_multiplier * multiplier;
                object->animation_speed_multiplier = product;
                if (maximum < product) {
                    object->animation_speed_multiplier = maximum;
                } else if (minimum > product) {
                    object->animation_speed_multiplier = minimum;
                }
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CatchUpForbidden(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "character=");
                if (s != 0) {
                    obj = GetNamedGameObjectInl(sys, s + 10);
                } else if (NuStrICmp(args[i], "FALSE") == 0) {
                    on = 0;
                }
            }
        }
        if (obj != 0) {
            obj->catch_up_forbidden = on;
        }
    }
    return 1;
}

i32 Action_SetTaggable(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time, f32 delta) {
    GAMEOBJECT *object;
    GAMEOBJECT *target = NULL;
    char *value;
    i32 index;
    i32 disabled = 0;
    object = NULL;
    if (first_time) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            object = packet->owner->objptr;
        }
        if (count > 0) {
            for (index = 0; index < count; ++index) {
                value = NuStrIStr(params[index], "character=");
                if (value != NULL) {
                    object = GetNamedGameObject(system, value + 10);
                } else if ((value = NuStrIStr(params[index], "tag_to=")) != NULL) {
                    target = GetNamedGameObject(system, value + 7);
                } else if (NuStrICmp(params[index], "FALSE") == 0) {
                    disabled = 1;
                }
            }
        }
        if (object != NULL) {
            if (disabled && (object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
                if (object->player.takeover_source != NULL) {
                    ReleaseTakeOver(object, 0);
                } else if (TagCharacter(object, target, 0) == 0) {
                    disabled = 0;
                }
                SetPlayer();
            }
            object->player.tag_flags = (object->player.tag_flags & ~APIOBJECT_TAG_DISABLED) | ((disabled << 1) & 2U);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CannotDropIn(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if ((s = NuStrIStr(args[i], "tag_to=")) != 0) {
                GetNamedGameObjectInl(sys, s + 7);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->cannot_drop_in = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_NotWithParty(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->not_with_party = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CanAttack(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    GAMEOBJECT *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->owner != 0 && packet->owner->objptr != 0) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->can_attack = on;
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_TakeDamage(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                 f32 dt) {
    GAMEOBJECT *obj = NULL;
    GAMEOBJECT *hitter = NULL;
    AIAREA *area = NULL;
    i32 damage = 1;
    i32 set = 0;
    if (first_time) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            obj = packet->owner->objptr;
        }
        if (param_count > 0) {
            for (i32 i = 0; i < param_count; i++) {
                char *value;
                if ((value = NuStrIStr(params[i], "character=")) != NULL) {
                    obj = GetNamedGameObjectInl(sys, value + 10);
                } else if ((value = NuStrIStr(params[i], "hitter=")) != NULL) {
                    hitter = GetNamedGameObjectInl(sys, value + 7);
                } else if ((value = NuStrIStr(params[i], "damage=")) != NULL) {
                    damage = (i32)AIParamToFloat(process, value + 7);
                } else if ((value = NuStrIStr(params[i], "PlayersInTriggerArea=")) != NULL) {
                    area = AISysFindArea(WORLD->ai_sys, value + 21);
                } else if (NuStrIStr(params[i], "opponent") != NULL) {
                    if (packet != NULL && packet->opponent != NULL && packet->opponent->owner != NULL) {
                        obj = packet->opponent->owner;
                        if (packet->owner != NULL && packet->owner->objptr != NULL) {
                            hitter = packet->owner->objptr;
                        }
                    }
                } else if ((value = NuStrIStr(params[i], "set=")) != NULL) {
                    set = (i32)AIParamToFloat(process, value + 4);
                    if (set < 0 || set > 16) {
                        set = 0;
                    }
                }
            }
        }
        if (set != 0) {
            GAMEOBJECT *o = Obj;
            for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
                if ((o->flags_1fc_word & 1) && o->ai_packet.creature_set == set) {
                    ObjHitObj(hitter, o, damage, 0, 0, 1);
                }
            }
        } else if (area != NULL) {
            for (i32 i = 0; i < PLAYERCOUNT; i++) {
                GAMEOBJECT *p = Player[i];
                if (p != NULL && (p->flags_1fc_word & 1) && (p->flags_1fc_word & 0x1000) && p->dead == 0 && (p->flags_1fc_word & 0x80) &&
                    (p->ai_area_bits & ((u64)1 << (area - area->system->areas))) != 0) {
                    ObjHitObj(hitter, p, damage, 0, 0, 1);
                    NewRumble(p->player.pad->bound_pad, 0.5f, 0);
                    NewBuzz(p->player.pad->bound_pad, 0.1f, 0);
                }
            }
        } else if (obj != NULL) {
            ObjHitObj(hitter, obj, damage, 0, 0, 1);
        }
    }
    return 1;
}

i32 Action_TagCharacter(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time, f32 delta) {
    GAMEOBJECT *object;
    GAMEOBJECT *target = NULL;
    APIOBJECT *found;
    char *value;
    i32 index;
    object = NULL;
    if (!first_time) {
        return 1;
    }
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    if (count == 0) {
        return 1;
    }
    for (index = 0; index < count; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            found = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 10) : NULL;
            object = found != NULL ? found->owner : NULL;
        } else if ((value = NuStrIStr(params[index], "tag_to=")) != NULL) {
            found = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 7) : NULL;
            target = found != NULL ? found->owner : NULL;
        }
    }
    if (object != NULL) {
        TagCharacter(object, target, 0);
        SetPlayer();
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_UseForce(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 count, i32 first, f32 dt) {
    GAMEOBJECT *object;
    i32 triggered_by_hit = 0;
    i32 candidate_count = 0;
    GIZFORCE *force;

    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    object = packet->owner->objptr;

    if (first != 0) {
        process->action_data_3 = 0;
        {
            GIZFORCE *candidates[16];
            for (i32 i = 0; i < count; i++) {
                if (NuStrICmp(params[i], "throwable") == 0) {
                    process->action_data_1 = 1;
                } else if (NuStrICmp(params[i], "inrange") == 0) {
                    process->action_data_2 = 1;
                } else if (NuStrICmp(params[i], "triggered_by_hit") == 0) {
                    triggered_by_hit = 1;
                } else {
                    char *name = NuStrIStr(params[i], "name");
                    if (name != 0) {
                        name += 5;
                    } else {
                        name = params[i];
                    }
                    if (name != 0 && candidate_count < 16) {
                        GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, force_gizmotype_id, name);
                        if (gizmo != 0 && gizmo->object != 0) {
                            force = (GIZFORCE *)gizmo->object;
                            candidates[candidate_count] = force;
                            if ((force->runtime_flags & 2) && !(force->runtime_flags & 0x10000)) {
                                candidate_count++;
                            }
                        }
                    }
                }
            }
            if (candidate_count != 0) {
                process->action_data_3 = candidates[qrand() / (0xffff / candidate_count + 1)];
            }
        }
    }

    force = (GIZFORCE *)process->action_data_3;
    if (force == 0) {
        return 1;
    }
    if (force->runtime_flags & 1) {
        if (triggered_by_hit != 0) {
            force->runtime_flags |= 0x8000;
        } else {
            packet->movement_look_target = &force->position;
            object->player.pad->runtime_flags |= GAMEPAD_AI_USE_FORCE;
            object->gizforce_target = force;
            if (process->action_data_1 != 0) {
                if (packet->nearest_opponent == 0) {
                    object->player.pad->runtime_flags &= ~GAMEPAD_AI_USE_FORCE;
                    object->gizforce_target = 0;
                }
                return 1;
            }
            if (GizForce_Complete(force) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" i32 Action_TriggerBlowUp(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                    f32 param_6) {
    i32 index;
    GIZMOBLOWUP *blowup;
    char *value;
    GIZMO *gizmo;
    blowup = NULL;
    if (param_5 != 0) {
        for (index = 0; index < param_4; ++index) {
            value = NuStrIStr(params[index], "name=");
            if (value != NULL) {
                gizmo = GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, value + 5);
                if (gizmo != NULL) {
                    blowup = (GIZMOBLOWUP *)gizmo->object;
                }
            }
        }
        if (blowup != NULL && (blowup->status_flags & BLOWUP_STATUS_BLOWN_UP) == 0) {
            GizmoBlowupBlowup(blowup, 1, -1, 1, NULL, 1);
        }
    }
    return 1;
}

struct FORCEPUSHPAD_s {
    u8 pad0[0x5a];
    u16 runtime_flags; // 0x5a
};

struct FORCEPUSHOBJ_s {
    u8 pad0[0x994];
    GAMEOBJECT *force_target; // 0x994
    u8 pad998[0x9c5 - 0x998];
    i8 character_context; // 0x9c5
    u8 pad9c6[0x1114 - 0x9c6];
    FORCEPUSHPAD_s *pad; // 0x1114
    u8 pad1118[0x1188 - 0x1118];
    GAMEOBJECT *force_action_target; // 0x1188
    u8 pad118c[0x1288 - 0x118c];

    union {
        u32 force_flags; // 0x1288

        struct {
            u32 : 10;
            u32 highlight_only : 1;
        };
    };
};

void FindForcePushTarget(FORCEPUSHOBJ_s *object, i32 activate, i32 target_filter);

// from lb1 legogame/aiactions_unk.cpp
extern "C" i32 Action_ForcePush(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, i32 argc, i32 flags, f32 time) {
    if (packet == 0 || packet->owner == 0 || packet->owner->objptr == 0) {
        return 1;
    }
    FORCEPUSHOBJ_s *obj = (FORCEPUSHOBJ_s *)packet->owner->objptr;
    if (flags != 0) {
        process->action_data_3 = 0;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "target=opponent") == 0) {
                process->action_data_3 = packet->opponent;
                if (process->action_data_3 == 0) {
                    return 1;
                }
            } else {
                char *value = NuStrIStr(args[i], "target=");
                if (value != 0) {
                    process->action_data_3 = GetNamedGameObject(sys, value + 7);
                    if (process->action_data_3 == 0) {
                        return 1;
                    }
                } else if (NuStrICmp(args[i], "forcepush_highlight_only") == 0) {
                    process->action_data_1 = 1;
                }
            }
        }
        if (obj->character_context == 0x1b && process->action_data_1 == 0 && obj->force_target != 0 && process->action_data_3 == 0) {
            obj->pad->runtime_flags |= 0x10;
            obj->force_action_target = obj->force_target;
            obj->highlight_only = process->action_data_1;
            obj->character_context = -1;
            obj->force_flags &= ~0x80000;
            FindForcePushTarget(obj, 0, 0);
        }
    }
    obj->pad->runtime_flags |= 0x10;
    obj->force_action_target = (GAMEOBJECT *)process->action_data_3;
    obj->highlight_only = process->action_data_1;
    if (*(GAMEOBJECT **)&process->action_data_4 != 0) {
        if (*(GAMEOBJECT **)&process->action_data_4 != obj->force_target) {
            return 1;
        }
    } else if (obj->character_context == 0x1b && obj->force_target != 0) {
        *(GAMEOBJECT **)&process->action_data_4 = obj->force_target;
    }
    return 0;
}

extern "C" i32 Action_DeflectPlayersPart(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                         i32 first_time, f32 elapsed) {
    i32 index;
    GAMEOBJECT *object;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL || !first_time) {
        return 1;
    }
    object = packet->owner->objptr;
    object->flags_ef0 |= APIOBJECT_DEFLECT_PLAYERS_PART;
    if (param_count != 0) {
        for (index = 0; index < param_count; ++index) {
            if (NuStrICmp(params[index], "FALSE") == 0) {
                object->flags_ef0 &= ~APIOBJECT_DEFLECT_PLAYERS_PART;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_SetPathCnxFlag(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                     i32 first_time, f32 param_6) {
    char *from;
    char *to;
    u32 add_flags;
    u32 remove_flags;
    i32 set;
    i32 both_ways;
    i32 index;
    i32 direction;
    both_ways = 0;
    set = 1;
    add_flags = 0;
    remove_flags = 0;
    from = NULL;
    to = NULL;
    if (sys == NULL || sys->path_sys == NULL || sys->path_sys->path_count == 0 || first_time == 0) {
        return 1;
    }

    for (index = 0; index < param_count; ++index) {
        u32 flag;
        char *match = NuStrIStr(params[index], (char *)"from");
        if (match != NULL) {
            from = match + 5;
            continue;
        }
        match = NuStrIStr(params[index], "to");
        if (match != NULL) {
            to = match + 3;
            continue;
        }
        flag = ParseAIPathCnxFlag(params[index]);
        if (flag != 0) {
            add_flags |= flag;
            if (flag == LEGO_AIPATHCNX_JUMP_NOW) {
                remove_flags |= LEGO_AIPATHCNX_DONT_JUMP_NOW;
            } else if (flag == LEGO_AIPATHCNX_DONT_JUMP_NOW) {
                remove_flags |= LEGO_AIPATHCNX_JUMP_NOW;
            } else if (flag == 0x20000000u) {
                both_ways = 1;
            }
            continue;
        }
        if (NuStrICmp(params[index], "bothways") == 0) {
            both_ways = 1;
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            set = 0;
        }
    }

    if (from != NULL && to != NULL) {
        AIPATHCNX *connection = (AIPATHCNX *)AIPAthFindPathCnx(sys, sys->path_sys->active_path, from, to, &direction);
        if (connection != NULL) {
            if (set) {
                connection->traversal_flags[direction] |= add_flags;
                connection->traversal_flags[direction] &= ~remove_flags;
            } else {
                connection->traversal_flags[direction] &= ~add_flags;
            }
            if (both_ways) {
                if (set) {
                    connection->traversal_flags[!direction] |= add_flags;
                    connection->traversal_flags[!direction] &= ~remove_flags;
                } else {
                    connection->traversal_flags[!direction] &= ~add_flags;
                }
            }
        }
    }
    return 1;
}

i32 Action_PlaySfx(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                   f32 delta_time) {
    NUVEC position;
    NUVEC *position_ptr;
    char *name;
    char play_count;
    f32 repeat_delay;
    f32 start_delay;
    i32 index;

    start_delay = 0.0f;
    repeat_delay = 0.0f;
    position_ptr = NULL;
    position.x = 1.0e9f;
    position.y = 1.0e9f;
    position.z = 1.0e9f;
    play_count = 1;
    name = NULL;
    if (first_time == 0) {
        return 1;
    }

    for (index = 0; index < param_count; ++index) {
        char *value;

        value = NuStrIStr(params[index], "name=");
        if (value != NULL) {
            name = value + 5;
            continue;
        }
        value = NuStrIStr(params[index], "playcount=");
        if (value != NULL) {
            play_count = (char)AIParamToFloat(processor, value + 10);
            continue;
        }
        value = NuStrIStr(params[index], "repdelay=");
        if (value != NULL) {
            repeat_delay = AIParamToFloat(processor, value + 9);
            continue;
        }
        value = NuStrIStr(params[index], "startdelay=");
        if (value != NULL) {
            start_delay = AIParamToFloat(processor, value + 11);
            continue;
        }
        value = NuStrIStr(params[index], "x=");
        if (value != NULL) {
            position.x = AIParamToFloat(processor, value + 2);
            continue;
        }
        value = NuStrIStr(params[index], "y=");
        if (value != NULL) {
            position.y = AIParamToFloat(processor, value + 2);
            continue;
        }
        value = NuStrIStr(params[index], "z=");
        if (value != NULL) {
            position.z = AIParamToFloat(processor, value + 2);
            continue;
        }
        value = NuStrIStr(params[index], "character_pos=");
        if (value != NULL) {
            GAMEOBJECT *object;
            object = GetNamedGameObject(sys, value + 14);
            position_ptr = &object->collision_position;
        }
    }

    if (position_ptr == NULL && position.x != 1000000000.0 && position.y != 1000000000.0 && position.z != 1000000000.0) {
        position_ptr = &position;
    }
    if (name != NULL) {
        PlayRepeatSfx(name, -1, start_delay, play_count, repeat_delay, position_ptr);
    }
    return 1;
}

struct AIPATHSYS_s;
struct AICREATURE_s;
struct AILOCATORSET_s;
struct AIAREA_s;
struct GameObject_s;
struct AIPATHCNX_s;
void Door_SetCamState(nuvec_s *camera, nuvec_s *target, i32 zero, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 follow, i32 zero2,
                      i32 borders);
struct GIZMOPICKUP_s;

struct GIZMOPICKUP_s {
    char name[8];     // 0x00
    nuvec_s position; // 0x08
    char type_code;   // 0x14
    u8 b15;           // 0x15
    u8 model_variant; // 0x16

    union {
        struct {
            u16 state_bit0 : 1;  // 0x18
            u16 enabled : 1;     // bit 1
            u16 visible : 1;     // bit 2
            u16 collected : 1;   // bit 3
            u16 state_bits4 : 3; //
            u16 activated : 1;   // bit 7
            u16 state_hi : 8;    //
        };

        u16 state; // 0x18
    }; // 0x17

    u8 pad19[0x1c - 0x19];
    f32 shadow_y;  // 0x1c
    u16 rot_x;     // 0x20
    u16 rot_z;     // 0x22
    u8 b24;        // 0x24
    u8 type_index; // 0x25
    u16 rotation;  // 0x26
    f32 timer;     // 0x28
};
struct GIZMOBLOWUPTYPE_s;

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_CameraCut(struct AISYS *sys_, struct AISCRIPTPROCESS *process_, struct AIPACKET *packet_, char **params,
                                i32 param_count, i32 first_time, f32 elapsed) {
    struct AISYS_s *sys = (struct AISYS_s *)sys_;
    struct AISCRIPTPROCESS *process = (struct AISCRIPTPROCESS *)process_;
    struct AIPACKET_s *packet = (struct AIPACKET_s *)packet_;
    nuvec_s target_position;
    nuvec_s camera_position;
    nuvec_s camera_delta;
    f32 range;
    i32 rotation_x;
    i32 rotation_y;
    i32 relative_rotation;
    i16 relative_yrot;
    char *target_locator;
    char *target_character;
    char *target_object;
    char *target_blowup;
    char *camera_locator;
    i32 follow_target;
    i32 borders;
    i32 use_current_camera;
    f32 start;
    f32 end;
    f32 blend_in;
    f32 blend_out;
    char *value;
    nuvec_s *target;
    AILOCATOR_s *locator;
    GameObject_s *object;
    nuhspecial_s special;
    CameraCutMtx_s *matrix;
    i32 index;

    start = 0.0f;
    end = 1e+09f;
    blend_in = 0.0f;
    blend_out = 0.0f;
    target_position.x = 1000000000.0f;
    target_position.y = 1000000000.0f;
    target_position.z = 1000000000.0f;
    camera_position.x = 1000000000.0f;
    camera_position.y = 1000000000.0f;
    camera_position.z = 1000000000.0f;
    camera_delta.x = 0.0f;
    camera_delta.y = 0.0f;
    camera_delta.z = 0.0f;
    range = 1.0f;
    follow_target = 0;
    use_current_camera = 0;
    borders = 1;
    target_locator = NULL;
    target_character = NULL;
    target_object = NULL;
    target_blowup = NULL;
    camera_locator = NULL;
    rotation_y = 0;
    rotation_x = 0;
    object = NULL;
    relative_rotation = 0;
    relative_yrot = 0;
    if (first_time != 0) {
        for (index = 0; index < param_count; ++index) {
            if (NuStrICmp("Reset", params[index]) == 0) {
                Door_SetCamState(NULL, NULL, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                return 1;
            } else if (NuStrICmp("use_current_campos", params[index]) == 0) {
                use_current_camera = 1;
            } else if ((value = NuStrIStr(params[index], "start_time=")) != NULL) {
                start = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 11);
            } else if (NuStrICmp("end_time=infinite", params[index]) == 0) {
                end = 1000000000.0f;
            } else if ((value = NuStrIStr(params[index], "end_time=")) != NULL) {
                end = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 9);
            } else if ((value = NuStrIStr(params[index], "blend_in_time=")) != NULL) {
                blend_in = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 14);
            } else if ((value = NuStrIStr(params[index], "blend_out_time=")) != NULL) {
                blend_out = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 15);
            } else if ((value = NuStrIStr(params[index], "tgt_locator=")) != NULL) {
                target_locator = value + 12;
            } else if ((value = NuStrIStr(params[index], "tgt_character=")) != NULL) {
                target_character = value + 14;
            } else if ((value = NuStrIStr(params[index], "tgt_obj=")) != NULL) {
                target_object = value + 8;
            } else if ((value = NuStrIStr(params[index], "tgt_blowup=")) != NULL) {
                target_blowup = value + 11;
            } else if ((value = NuStrIStr(params[index], "cam_locator=")) != NULL) {
                camera_locator = value + 12;
            } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
                range = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 6);
            } else if ((value = NuStrIStr(params[index], "roty=")) != NULL) {
                rotation_y = (i32)AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 5) * (65536 / 360.0f);
            } else if ((value = NuStrIStr(params[index], "rotx=")) != NULL) {
                rotation_x = -(i32)AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 5) * (65536 / 360.0f);
            } else if ((value = NuStrIStr(params[index], "relative_yrot=")) != NULL) {
                relative_rotation = 1;
                relative_yrot = (i16)(-(i32)AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 14)) * (65536 / 360.0f);
            } else if (NuStrICmp(params[index], "FollowTgt") == 0) {
                follow_target = 1;
            } else if ((value = NuStrIStr(params[index], "dcampos_x=")) != NULL) {
                camera_delta.x = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 10);
            } else if ((value = NuStrIStr(params[index], "dcampos_y=")) != NULL) {
                camera_delta.y = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 10);
            } else if ((value = NuStrIStr(params[index], "dcampos_z=")) != NULL) {
                camera_delta.z = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 10);
            } else if ((value = NuStrIStr(params[index], "campos_x=")) != NULL) {
                camera_position.x = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 9);
            } else if ((value = NuStrIStr(params[index], "campos_y=")) != NULL) {
                camera_position.y = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 9);
            } else if ((value = NuStrIStr(params[index], "campos_z=")) != NULL) {
                camera_position.z = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 9);
            } else if ((value = NuStrIStr(params[index], "tgtpos_x=")) != NULL) {
                target_position.x = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 9);
            } else if ((value = NuStrIStr(params[index], "tgtpos_y=")) != NULL) {
                target_position.y = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 9);
            } else if ((value = NuStrIStr(params[index], "tgtpos_z=")) != NULL) {
                target_position.z = AIParamToFloat((struct AISCRIPTPROCESS *)process, value + 9);
            } else if (NuStrICmp("no_borders", params[index]) == 0) {
                borders = 0;
            }
        }

        target = NULL;
        if (target_locator != NULL) {
            locator = (struct AILOCATOR_s *)AIPathFindLocator((struct AISYS *)sys, target_locator);
            if (locator == NULL) {
                return 1;
            }
            target = &locator->position;
        } else if (target_character != NULL) {
            if (packet != NULL && packet->pd0 != NULL && NuStrICmp(target_character, "myself") == 0) {
                object = packet->pd0->obj;
            } else if (((APIOBJECT_s * (*)(AISYS_s *, char *)) GetNamedGameObjectCallback) != NULL) {
                APIOBJECT_s *named =
                    (struct Unk_AIPacketObj *)((APIOBJECT_s * (*)(AISYS_s *, char *)) GetNamedGameObjectCallback)(sys, target_character);
                if (named != NULL) {
                    object = named->obj;
                }
            }
            if (object == NULL) {
                return 1;
            }
            target = &object->v80;
        } else if (target_object != NULL) {
            if (NuSpecialFind(WORLD->current_gscn, &special, target_object, 1) == 0) {
                return 1;
            }
            target = NuSpecialGetDrawPos(&special);
        } else if (target_blowup != NULL) {
            gizmo_s *gizmo = (struct gizmo_s *)GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, target_blowup);
            if (gizmo == NULL) {
                return 1;
            }
            target = &((GIZMOBLOWUP_s *)gizmo->object)->mid_position;
        } else {
            if (target_position.x == 1000000000.0f || target_position.y == 1000000000.0f || target_position.z == 1000000000.0f) {
                return 1;
            }
            target = &target_position;
        }
        if (target != NULL) {
            if (use_current_camera != 0) {
                matrix = (CameraCutMtx_s *)NuCameraGetMtx();
                if (matrix != NULL) {
                    camera_position = matrix->translation;
                    NuVecAdd(&camera_position, &camera_position, &camera_delta);
                    goto camera_ready;
                }
            } else {
                if (camera_position.x != 1000000000.0f && camera_position.y != 1000000000.0f && camera_position.z != 1000000000.0f) {
                    goto camera_ready;
                }
                if (camera_locator != NULL) {
                    locator = (struct AILOCATOR_s *)AIPathFindLocator((struct AISYS *)sys, camera_locator);
                    if (locator != NULL) {
                        camera_position = locator->position;
                        goto camera_ready;
                    }
                }
            }
            if (object != NULL && relative_rotation != 0) {
                rotation_y = (u16)object->movement_facing_angle + relative_yrot;
            }
            camera_position.x = 0.0f;
            camera_position.y = 0.0f;
            camera_position.z = range;
            NuVecRotateX(&camera_position, &camera_position, rotation_x);
            NuVecRotateY(&camera_position, &camera_position, rotation_y);
            NuVecAdd(&camera_position, &camera_position, target);
        camera_ready:
            Door_SetCamState(&camera_position, target, 0, start, end, blend_in, blend_out, follow_target, 0, borders);
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_DynamicCameraCut(struct AISYS *sys, struct AISCRIPTPROCESS *process, struct AIPACKET *packet_, char **params,
                                       i32 param_count, i32 first_time, f32 elapsed) {
    struct AIPACKET_s *packet = (struct AIPACKET_s *)packet_;
    nuvec_s target_position;
    nuvec_s camera_position;
    nuvec_s camera_offset;
    i32 flags;
    f32 range;
    i32 rotation_x;
    i32 rotation_y;
    i32 rotation_z;
    f32 start_time;
    f32 blend_in_time;
    f32 end_time;
    f32 blend_out_time;
    f32 blend_time;
    f32 hold_time;
    f32 max_time;
    i32 borders;
    i32 use_current_position;
    i8 mode;
    i8 interpolation;
    struct nugspline_s *spline;
    char *target_locator;
    char *target_character;
    char *target_object;
    char *target_blowup;
    char *camera_locator;
    char *value;
    nuvec_s *target;
    AILOCATOR_s *locator;
    GameObject_s *object;
    nuhspecial_s special;
    i32 have_camera_position;
    CameraCutMtx_s *matrix;
    i32 index;

    start_time = 0.0f;
    end_time = 1000000000.0f;
    blend_time = 0.0f;
    hold_time = 0.0f;
    have_camera_position = 0;
    max_time = 0.0f;
    use_current_position = 0;
    blend_in_time = 0.0f;
    borders = 1;
    blend_out_time = 0.0f;
    flags = 0;
    target = NULL;
    target_locator = NULL;
    target_position.x = 1000000000.0f;
    target_character = NULL;
    target_position.y = 1000000000.0f;
    target_object = NULL;
    target_position.z = 1000000000.0f;
    target_blowup = NULL;
    camera_position.x = 1000000000.0f;
    camera_locator = NULL;
    camera_position.y = 1000000000.0f;
    mode = -1;
    camera_position.z = 1000000000.0f;
    interpolation = -1;
    rotation_y = 0;
    rotation_x = 0;
    camera_offset.x = 0.0f;
    rotation_z = 0;
    camera_offset.y = 0.0f;
    spline = NULL;
    camera_offset.z = 0.0f;
    range = 1.0f;
    if (first_time != 0) {
        for (index = 0; index < param_count; ++index) {
            if (NuStrICmp("use_current_campos", params[index]) == 0) {
                use_current_position = 1;
                flags |= 0x100;
            } else if ((value = NuStrIStr(params[index], "attach_to_spline=")) != NULL) {
                flags |= 0x2000;
                spline = NuSplineFind(WORLD->current_gscn, value + 17);
            } else if ((value = NuStrIStr(params[index], "spline_dist_offset=")) != NULL) {
                flags |= 0x4000;
                range = AIParamToFloat(process, value + 17);
            } else if ((value = NuStrIStr(params[index], "start_time=")) != NULL) {
                flags |= 0x200;
                start_time = AIParamToFloat(process, value + 11);
            } else if ((value = NuStrIStr(params[index], "blend_time=")) != NULL) {
                flags |= 0x800;
                blend_time = AIParamToFloat(process, value + 11);
            } else if ((value = NuStrIStr(params[index], "blend_in_time=")) != NULL) {
                blend_in_time = AIParamToFloat(process, value + 14);
            } else if ((value = NuStrIStr(params[index], "blend_out_time=")) != NULL) {
                blend_out_time = AIParamToFloat(process, value + 15);
            } else if ((value = NuStrIStr(params[index], "end_time=")) != NULL) {
                flags |= 0x400;
                end_time = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "max_time=")) != NULL) {
                max_time = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "hold_time=")) != NULL) {
                flags |= 0x1000;
                hold_time = AIParamToFloat(process, value + 10);
            } else if ((value = NuStrIStr(params[index], "tgt_locator=")) != NULL) {
                target_locator = value + 12;
            } else if ((value = NuStrIStr(params[index], "tgt_character=")) != NULL) {
                target_character = value + 14;
            } else if ((value = NuStrIStr(params[index], "tgt_obj=")) != NULL) {
                target_object = value + 8;
            } else if ((value = NuStrIStr(params[index], "tgt_blowup=")) != NULL) {
                target_blowup = value + 11;
            } else if ((value = NuStrIStr(params[index], "cam_locator=")) != NULL) {
                camera_locator = value + 12;
            } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
                flags |= 0x1;
                range = AIParamToFloat(process, value + 6);
            } else if ((value = NuStrIStr(params[index], "cont_roty=")) != NULL) {
                flags |= 0x20;
                rotation_y = (i32)((i32)AIParamToFloat(process, value + 10) * (65536 / 360.0f));
            } else if ((value = NuStrIStr(params[index], "roty=")) != NULL) {
                flags |= 0x4;
                rotation_y = (i32)((i32)AIParamToFloat(process, value + 5) * (65536 / 360.0f));
            } else if ((value = NuStrIStr(params[index], "cont_rotx=")) != NULL) {
                flags |= 0x10;
                rotation_x = (i32)((i32)AIParamToFloat(process, value + 10) * (65536 / 360.0f));
            } else if ((value = NuStrIStr(params[index], "rotx=")) != NULL) {
                flags |= 0x2;
                rotation_x = (i32)(-(i32)AIParamToFloat(process, value + 5) * (65536 / 360.0f));
            } else if ((value = NuStrIStr(params[index], "cont_rotz=")) != NULL) {
                flags |= 0x40;
                rotation_z = (i32)((i32)AIParamToFloat(process, value + 10) * (65536 / 360.0f));
            } else if ((value = NuStrIStr(params[index], "rotz=")) != NULL) {
                flags |= 0x8;
                rotation_z = (i32)(-(i32)AIParamToFloat(process, value + 5) * (65536 / 360.0f));
            } else if ((value = NuStrIStr(params[index], "campos_x=")) != NULL) {
                camera_position.x = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "campos_y=")) != NULL) {
                camera_position.y = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "campos_z=")) != NULL) {
                camera_position.z = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "tgtpos_x=")) != NULL) {
                target_position.x = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "tgtpos_y=")) != NULL) {
                target_position.y = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "tgtpos_z=")) != NULL) {
                target_position.z = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "dcampos_x=")) != NULL) {
                camera_offset.x = AIParamToFloat(process, value + 10);
            } else if ((value = NuStrIStr(params[index], "dcampos_y=")) != NULL) {
                camera_offset.y = AIParamToFloat(process, value + 10);
            } else if ((value = NuStrIStr(params[index], "dcampos_z=")) != NULL) {
                camera_offset.z = AIParamToFloat(process, value + 10);
            } else if (NuStrICmp("no_borders", params[index]) == 0) {
                borders = 0;
            } else if (NuStrICmp("mode=follow", params[index]) == 0) {
                mode = 0;
            } else if (NuStrICmp("mode=static", params[index]) == 0) {
                mode = 1;
            } else if (NuStrICmp("linear", params[index]) == 0) {
                interpolation = 0;
            } else if (NuStrICmp("slowfastslow", params[index]) == 0) {
                interpolation = 2;
            } else if (NuStrICmp("slowfast", params[index]) == 0) {
                interpolation = 1;
            } else if (NuStrICmp("fastslowfast", params[index]) == 0) {
                interpolation = 4;
            } else if (NuStrICmp("fastslow", params[index]) == 0) {
                interpolation = 3;
            }
        }
        if (target_locator != NULL) {
            locator = (AILOCATOR_s *)AIPathFindLocator(sys, target_locator);
            if (locator != NULL) {
                target = &locator->position;
            }
        } else if (target_character != NULL) {
            if (packet != NULL && packet->pd0 != NULL && NuStrICmp(target_character, "myself") == 0) {
                object = packet->pd0->obj;
            } else {
                object = (GameObject_s *)GetNamedGameObject(sys, target_character);
            }
            if (object != NULL) {
                target = &object->v80;
            }
        } else if (target_object != NULL) {
            if (NuSpecialFind(WORLD->current_gscn, &special, target_object, 1) != 0) {
                target = NuSpecialGetDrawPos(&special);
            }
        } else if (target_blowup != NULL) {
            gizmo_s *gizmo = (gizmo_s *)GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, target_blowup);
            if (gizmo != NULL) {
                target = &((GIZMOBLOWUP_s *)gizmo->object)->mid_position;
            }
        } else if (target_position.x != 1000000000.0f && target_position.y != 1000000000.0f && target_position.z != 1000000000.0f) {
            target = &target_position;
        }
        if (target != NULL) {
            flags |= 0x80;
        }

        if (use_current_position != 0) {
            matrix = (CameraCutMtx_s *)NuCameraGetMtx();
            if (matrix != NULL) {
                camera_position = matrix->translation;
                have_camera_position = 1;
            }
        } else if (camera_position.x != 1000000000.0f && camera_position.y != 1000000000.0f && camera_position.z != 1000000000.0f) {
            have_camera_position = 1;
        } else if (camera_locator != NULL) {
            locator = (AILOCATOR_s *)AIPathFindLocator(sys, camera_locator);
            if (locator != NULL) {
                camera_position = locator->position;
                have_camera_position = 1;
            }
        }
        if (spline != NULL) {
            PointAlongSpline(spline, 0.0f, &camera_position, NULL, NULL, 0);
            if (mode == -1) {
                mode = 2;
            }
        } else if (have_camera_position != 0) {
            flags |= 0x100;
            NuVecAdd(&camera_position, &camera_position, &camera_offset);
            if (mode == -1) {
                mode = 1;
            }
        } else {
            if (target != NULL) {
                camera_position.x = 0.0f;
                camera_position.y = 0.0f;
                camera_position.z = range;
                NuVecRotateX(&camera_position, &camera_position, rotation_x);
                NuVecRotateY(&camera_position, &camera_position, rotation_y);
                NuVecAdd(&camera_position, &camera_position, target);
            }
            if (mode == -1) {
                mode = 0;
            }
        }
        GameCameraMakeMiniCut3(flags, range, rotation_x, rotation_y, rotation_z, target, 0, &camera_position, start_time, blend_in_time,
                               end_time, blend_out_time, blend_time, hold_time, max_time, borders, spline, mode, interpolation);
    }
    return 1;
}

// from lb1 legogame/aiactions_unk.cpp
// The game measures "spline_dist_offset=" with the length of
// "attach_to_spline=", so its value starts two characters early.

i32 Action_EndCameraCut(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                        f32 elapsed) {
    char *value;
    i32 i;

    if (first_time != 0 && MiniCutCam != 0) {
        for (i = 0; i < param_count; ++i) {
            value = NuStrIStr(params[i], "end_time=");
            if (value != NULL) {
                ObstacleCamEnd = AIParamToFloat(processor, value + 9);
                ObstacleCamEnd += ObstacleCamTime;
            } else {
                value = NuStrIStr(params[i], "blend_out_time=");
                if (value != NULL) {
                    ObstacleCamBlendOutTime = AIParamToFloat(processor, value + 15);
                }
            }
        }
    }
    return 1;
}

extern "C" i32 Action_DontRaycastLOS(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                     f32 param_6) {
    i32 index;
    if (param_5 != 0 && WORLD->object_sys != NULL) {
        WORLD->object_sys->flags_word |= 1u;
        for (index = 0; index < param_4; ++index) {
            if (NuStrICmp(params[index], (char *)AIScriptFalse) == 0) {
                WORLD->object_sys->flags_word &= ~1u;
            }
        }
    }
    return 1;
}

extern "C" i32 Action_SetForceBack(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6) {
    i32 index;
    APIOBJECT *lookup;
    GAMEOBJECT *object;
    NUVEC *position;
    f32 radius;
    i32 type;
    i32 enabled;
    char *value;
    AILOCATOR *locator;

    radius = 1.5f;
    object = NULL;
    enabled = 1;
    type = 0;
    position = NULL;
    if (param_5 == 0) {
        return 1;
    }

    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    for (index = 0; index < param_4; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            {
                lookup = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(sys, value + 10) : NULL;
                object = lookup != NULL ? lookup->owner : NULL;
            }
        } else if ((value = NuStrIStr(params[index], "locator=")) != NULL) {
            locator = AIPathFindLocator(sys, value + 8);
            if (locator != NULL) {
                position = &locator->position;
            }
        } else if ((value = NuStrIStr(params[index], "radius=")) != NULL) {
            radius = AIParamToFloat(processor, value + 7);
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            enabled = 0;
        } else if (NuStrICmp(params[index], "type=CHOKE") == 0) {
            type = 1;
        } else if (NuStrICmp(params[index], "type=DROID") == 0) {
            type = 2;
        } else if (NuStrICmp(params[index], "type=ComboOpponent") == 0) {
            type = 3;
        }
    }

    if (enabled != 0) {
        if (object != NULL || position != NULL) {
            SetForceBack(object, position, radius, type);
        }
    } else {
        ResetForceBack();
    }
    return 1;
}
