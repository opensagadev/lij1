// legogame/gizactions_0047ec70.cpp: ported from saga-pc.
#include <new>
#include "gameapi/ai/aisys/gameaiscript.h"
#include "legoapi/audio/radio.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/gizmos/traps/gizturrets.h"
#include "legoapi/gizmos/trigger/gizspecial.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/particles.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuvec.h"
#include "legoapi/ai/core/aisysall.h"
#include "legoapi/ai/game/creature.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" i32 turret_gizmotype_id;

extern "C" void GizActions_PlaySpecial(GIZFLOW *flow, FLOWBOX *unused, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    i32 forward = 1;
    i32 snap = 0;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "Name");
        if (value != NULL) {
            name = value + NuStrLen("Name") + 1;
        } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
            forward = 0;
        } else if (NuStrICmp(params[i], "FORWARD") == 0) {
            forward = 1;
        } else if (NuStrICmp(params[i], "SNAP") == 0) {
            snap = 1;
        }
    }
    if (name != NULL) {
        GIZMO *gizmo = GizmoFindByName((GIZMOSYS *)flow->gizmo_sys, gizspecial_gizmotype_id, name);
        if (gizmo != NULL) {
            GIZSPECIAL_s *special = (GIZSPECIAL_s *)gizmo->object;
            if (special != NULL) {
                if (forward != 0) {
                    if (snap != 0) {
                        GameAnimSet_JumpToEnd(special->anim_set);
                    } else {
                        GameAnimSet_Play(special->anim_set, 1.0f, 0);
                    }
                } else if (snap != 0) {
                    GameAnimSet_JumpToStart(special->anim_set);
                } else {
                    GameAnimSet_Play(special->anim_set, -1.0f, 0);
                }
            }
        }
    }
}

extern "C" void GizActions_PlayForce(GIZFLOW *flow, FLOWBOX *unused, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    i32 forward = 1;
    i32 snap = 0;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "Name");
        if (value != NULL) {
            name = value + NuStrLen("Name") + 1;
        } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
            forward = 0;
        } else if (NuStrICmp(params[i], "FORWARD") == 0) {
            forward = 1;
        } else if (NuStrICmp(params[i], "SNAP") == 0) {
            snap = 1;
        }
    }
    if (name != NULL) {
        GIZMO *gizmo = GizmoFindByName((GIZMOSYS *)flow->gizmo_sys, force_gizmotype_id, name);
        if (gizmo != NULL) {
            GIZFORCE *force;
            force = (GIZFORCE *)gizmo->object;
            if (force != NULL) {
                if (forward != 0) {
                    if (snap != 0) {
                        force->runtime_flags |= GIZFORCE_COMPLETION_PENDING;
                        GameAnimSet_JumpToEnd(force->anim_set);
                    } else {
                        GizForce_PlayForwards(force);
                    }
                } else if (snap != 0) {
                    GameAnimSet_JumpToStart(force->anim_set);
                } else {
                    GizForce_PlayBackwards(force);
                }
            }
        }
    }
}

extern "C" void GizActions_PlayRadio(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    char *special_name;
    char *blowup_name;
    i32 play;
    i32 index;
    special_name = NULL;
    play = 1;
    blowup_name = NULL;
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], "BlowUp=");
        if (value != NULL) {
            blowup_name = value + NuStrLen("BlowUp=");
        } else if ((value = NuStrIStr(params[index], "Special=")) != NULL) {
            special_name = value + NuStrLen("Special=");
        } else if (NuStrICmp(params[index], "FALSE") == 0) {
            play = 0;
        }
    }
    if (special_name != NULL || blowup_name != NULL) {
        PlayRadio(special_name, blowup_name, play);
    }
}

extern "C" void GizActions_PlayCutscene(GIZFLOW *unused0, FLOWBOX *unused1, char **params, i32 count) {
    i32 i;
    char *name = NULL;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != NULL) {
            name = value + NuStrLen("name=");
        }
    }
    NewCutScene(NULL, WorldInfo_CurrentlyActive()->cutscene_sys, name, 0);
}

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);

struct GIZFLOW_s {          // size 0x10
    GIZMOSYS_s *gizmo_sys;  // 0x0
    i32 flowbox_count;      // 0x4
    FLOWBOX *flowboxes;     // 0x8
    u8 frame;               // 0xc
    u8 pointers_need_reset; // 0xd
};
struct FLOWBOX_s;
struct CUTINFO_s;
CUTINFO_s *CutScene_Find(CUTSYS *system, char *name);
struct CutsceneHolder_unk;
void FUN_005fd5d0(CutsceneHolder_unk *h);

// from lb1 legogame/unk_00481b80.cpp
void GizActions_StopCutscene(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name=");
        if (value != 0) {
            name = value + NuStrLen("name=");
        }
    }
    if (name != 0) {
        CUTINFO_s *cutscene = CutScene_Find((CUTSYS *)WORLD->cutscene_sys, name);
        if (cutscene != 0) {
            FUN_005fd5d0((CutsceneHolder_unk *)cutscene);
        }
    }
}

struct GIZMOBLOWUP_s {
    u8 pad0[0x128 - 0x0];
};

GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *wi, char *name);
extern i32 obstacle_gizmotype_id;
extern i32 teleport_gizmotype_id;
i32 SuperCounter_CharCheck(i32 id1, nuvec_s *pos, i32 id3, char *base, char *mask, i32 count);
struct SUPERCOUNTER;
extern SUPERCOUNTER *g_unk00aab334;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;

// from lb1 legogame/unk_00481b80.cpp
void GizActions_SetSuperCounter(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, int count) {
    i32 char_id = -1;
    i32 teleport_index = -1;
    char *char_name = 0;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZMOBLOWUP_s *blowup = 0;
    char *obstacle = 0;
    char *teleport = 0;
    char *out = 0;
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "char_name=");
        if (value != 0) {
            char_name = value + NuStrLen("char_name") + 1;
        } else if ((value = NuStrIStr(params[i], "blowup=")) != 0) {
            value += NuStrLen("blowup") + 1;
            blowup = GizmoBlowUp_FindByName(world, value);
        } else if ((value = NuStrIStr(params[i], "obstacle=")) != 0) {
            value += NuStrLen("obstacle") + 1;
            GIZMO *gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                obstacle = (char *)gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "teleport0=")) != 0) {
            value += NuStrLen("teleport0") + 1;
            GIZMO *gizmo = GizmoFindByName(world->gizmo_sys, teleport_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                teleport_index = 1;
                teleport = (char *)gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "teleport1=")) != 0) {
            value += NuStrLen("teleport1") + 1;
            GIZMO *gizmo = GizmoFindByName(world->gizmo_sys, teleport_gizmotype_id, value);
            if (gizmo != 0 && gizmo->object != 0) {
                teleport_index = 3;
                teleport = (char *)gizmo->object;
            }
        }
    }
    if (char_name != 0) {
        char_id = CharIDFromName(char_name);
    }
    if (blowup != 0) {
        out = (char *)blowup + 0x58;
    } else if (obstacle != 0) {
        out = obstacle + 0x10;
    } else if (teleport != 0 && teleport_index != -1) {
        out = teleport + 0x40 + teleport_index * 12;
    }
    if (char_id != -1 && out != 0) {
        SuperCounter_CharCheck(char_id, (nuvec_s *)out, WORLD->level_idx, (char *)g_unk00aab334, ((char *)&Game + 0x7f7c), 1);
    }
}

extern "C" void GizActions_HitBlowup(GIZFLOW *unused0, FLOWBOX *unused1, char **params, i32 count) {
    i32 index;
    i8 gizmo_type = 0;
    char *name = NULL;
    i32 damage = 0;
    if (0 >= count) {
        return;
    }
    for (index = 0; index < count; ++index) {
        char *value = NuStrIStr(params[index], (char *)"name=");
        if (value != NULL) {
            name = value + NuStrLen("name=");
        } else if (NuStrICmp(params[index], "BLOWUP") == 0) {
            gizmo_type = 0;
        } else if (NuStrICmp(params[index], "TURRET") == 0) {
            gizmo_type = 1;
        } else if ((value = NuStrIStr(params[index], (char *)"damage=")) != NULL) {
            value += NuStrLen("damage=");
            damage = (i32)NuAToF(value);
        }
    }
    if (name == NULL || damage == 0) {
        return;
    }
    switch (gizmo_type) {
        case 0: {
            GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, name);
            if (gizmo != NULL && gizmo->object != NULL) {
                GizmoBlowupBlowup((GIZMOBLOWUP *)gizmo->object, 1, -1, damage, NULL, 1);
            }
            break;
        }
        case 1: {
            GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, turret_gizmotype_id, name);
            if (gizmo != NULL && gizmo->object != NULL) {
                GizTurrets_Hit(WORLD, (GIZTURRET_s *)gizmo->object, NULL, -1, damage);
            }
            break;
        }
    }
}

void GizActions_ActivateBelt(GIZFLOW *unused0, FLOWBOX *unused1, char **params, int count) {
    i32 index;
    i8 active = 1;
    for (index = 0; index < count; ++index) {
        if (NuStrICmp(params[index], "FALSE") == 0) {
            active = 0;
        } else if (NuStrICmp(params[index], "TRUE") == 0) {
            active = 1;
        }
    }
    WorldInfo_CurrentlyActive()->belt_active = active;
}

extern "C" void GizActions_EnableSock(GIZFLOW *unused0, FLOWBOX *unused1, char **params, i32 count) {
    i32 i;
    i32 enabled = 1;
    i32 index = -1;
    for (i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], (char *)"ix=");
        if (value != NULL) {
            index = (i32)NuAToF(value + 3);
        } else {
            value = NuStrIStr(params[i], "name=");
            if (value != NULL) {
                SOCK *sock = FindSock(WORLD->sock_sys, value + 5);
                if (sock != NULL) {
                    index = sock - WORLD->sock_sys->socks;
                }
            } else if (NuStrIStr(params[i], "FALSE") != NULL) {
                enabled = 0;
            }
        }
    }
    if (enabled != 0) {
        SockOn(WORLD->sock_sys, index);
    } else {
        SockOff(WORLD->sock_sys, index);
    }
}

struct GRABBERSYS_s;
struct CHARACTERMODEL_s;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    }; // 0x00

    union {
        f32 previous_time;
        f32 field_0x04;
    }; // 0x04

    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c

    union {
        f32 blend_source_time;
        f32 time;
    }; // 0x10

    union {
        f32 blend_target_time;
        f32 time2;
    }; // 0x14

    u8 pad18[0x20 - 0x18];

    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20

    u8 pad24[0x30 - 0x24];

    union {
        u8 flags;
        u8 field_0x30;
    }; // 0x30

    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36

    union {
        i16 previous_animation;
        i16 field_0x38;
    }; // 0x38

    union {
        i16 requested_animation;
        i16 field_0x3a;
    }; // 0x3a

    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f;              // 0x3f
    u8 event_mask;            // 0x40
    u8 pad_0x41;              // 0x41

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    f32 field_0x44; // 0x44
};
struct GameObject_s;
struct GIZOBSTACLE_s;

struct GRABBERSYS_s {
    numtx_s matrix;      // 0x00
    numtx_s grab_matrix; // 0x40
    u8 pad80[0x540 - 0x80];
    numtx_s carried_matrix;      // 0x540
    NUVEC initial_position;      // 0x580
    NUVEC position;              // 0x58c
    NUVEC velocity;              // 0x598
    NUVEC target_velocity;       // 0x5a4
    CHARACTERMODEL_s *model;     // 0x5b0
    ANIMPACKET_s anim;           // 0x5b4
    nuhspecial_s special;        // 0x5fc
    nuhspecial_s shadow_special; // 0x608
    GameObject_s *victim;        // 0x614
    GIZOBSTACLE_s *act;          // 0x618
    GIZOBSTACLE_s *dir[4];       // 0x61c
    GIZMOBLOWUP_s *blowup;       // 0x62c
    f32 scale;                   // 0x630
    f32 speed;                   // 0x634
    f32 radius;                  // 0x638
    f32 stuck_timer;             // 0x63c
    f32 floor_h;                 // 0x640
    f32 carried_height_offset;   // 0x644
    f32 shadow_h;                // 0x648
    f32 animation_timer;         // 0x64c
    f32 timer;                   // 0x650
    i32 grab_effect;             // 0x654
    u16 shadow_z_angle;          // 0x658
    u16 shadow_x_angle;          // 0x65a
    i16 character;               // 0x65c
    i16 platform_id;             // 0x65e
    i16 min_rot;                 // 0x660
    i16 max_rot;                 // 0x662
    i16 rot_min_cur;             // 0x664
    i16 rot_max_cur;             // 0x666
    u16 yaw;                     // 0x668
    u16 target_yaw;              // 0x66a
    u16 start_ang;               // 0x66c
    u8 state;                    // 0x66e
    u8 move;                     // 0x66f
    u8 invert_x;                 // 0x670
    u8 pad671;                   // 0x671
    u8 active;                   // 0x672
    u8 show_grabber;             // 0x673

    union {
        u32 flags; // 0x694

        struct {
            u32 : 1;
            u32 lifted : 1;             // 0x2
            u32 latched : 1;            // 0x4
            u32 held : 1;               // 0x8
            u32 rotate : 1;             // 0x10
            u32 shadow : 1;             // 0x20
            u32 can_bounce : 1;         // 0x40
            u32 seek_to_plug : 1;       // 0x80
            u32 can_bounce_heavy : 1;   // 0x100
            u32 crane : 1;              // 0x200
            u32 swap_blowup : 1;        // 0x400
            u32 magnet : 1;             // 0x800
            u32 drop_when_disabled : 1; // 0x1000
        } bits;
    }; // 0x674

    i16 sfx[7]; // 0x678
};

// from lb1 batman/unk_00481b80.cpp
void GizActions_ActivateGrabber(GIZFLOW *flow, FLOWBOX *box, char **params, int count) {
    if ((struct GRABBERSYS_s *)WORLD->grabber != 0) {
        for (i32 index = 0; index < count; ++index) {
            if (NuStrICmp(params[index], "TRUE") == 0) {
                ((struct GRABBERSYS_s *)WORLD->grabber)->active = 1;
            }
            if (NuStrICmp(params[index], "FALSE") == 0) {
                ((struct GRABBERSYS_s *)WORLD->grabber)->active = 0;
            }
            if (NuStrICmp(params[index], "GrabberVisible") == 0) {
                ((struct GRABBERSYS_s *)WORLD->grabber)->show_grabber = 1;
            }
            if (NuStrICmp(params[index], "GrabberInvisible") == 0) {
                ((struct GRABBERSYS_s *)WORLD->grabber)->show_grabber = 1;
            }
        }
    }
}

struct AIPACKET_s;
struct AIGROUP_s;
struct AIPATH_s;
struct AIPATHCNX_s;
struct AIPATHNODE_s;

struct SOCKPOSITION_s {
    u8 unknown_0;              // 0x00
    i8 sock_index;             // 0x01
    i16 segment;               // 0x02
    f32 ratio;                 // 0x04
    NUVEC midpoint;            // 0x08
    NUVEC camera_position;     // 0x14
    SOCKROT camera_rotation;   // 0x20
    SOCKROT midpoint_rotation; // 0x24
    i16 next_segment;          // 0x28
    i8 candidate_count;        // 0x2a
    u8 flags;                  // 0x2b
    f32 distance;              // 0x2c
    f32 normalized_distance;   // 0x30
    u32 candidate_mask;        // 0x34
};
struct PLUG_s;
struct ATTRACTO_s;
struct GIZDIG_s;
struct PLAYERITEM_s;
struct PART_s;
struct SPINNER_s;
struct GRAPPLE_s;
struct TECHNO_s;
struct TIGHTROPE_s;
struct TUBE_s;
struct ZIPUP_s;

struct SOCKROT_s {
    u16 x; // 0x00
    u16 y; // 0x02
};
struct COINPACKET_s;
struct GAMEPAD_s;
struct SUIT_s;
struct BATARANG_s;
struct TORPEDOPACKET_s;

struct GameObjectLight_s {
    NuDynamicLight *light; // 0x00
    u8 pad4[0x2c - 0x4];
};
struct AILOCATOR_s;

struct NUJOINTANIM_s {
    f32 rx; // 0x00
    f32 ry; // 0x04
    f32 rz; // 0x08
    u8 padc[0x24 - 0xc];
    i16 rot_max[3]; // 0x24
    i16 rot_min[3]; // 0x2a
    u8 joint;       // 0x30
    u8 flags;       // 0x31
    u16 pad32;      // 0x32
};
struct AIPATHCNXHELPER_s;
struct GIZFORCE_s;

struct GameObject_s {
    GameObject_s *objptr;  // 0x00
    struct AIPACKET_s *p4; // 0x04

    union {
        char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s

        struct {
            f32 anim_time;         // 0x08
            f32 anim_time_b;       // 0x0c
            f32 blend_elapsed;     // 0x10
            f32 blend_duration;    // 0x14
            f32 blend_source_time; // 0x18
            f32 blend_target_time; // 0x1c
            u8 pad20[0x28 - 0x20];
            f32 anim_time_secondary; // 0x28
            u8 pad2c[0x38 - 0x2c];
            u8 anim_flags;              // 0x38
            u8 anim_blending;           // 0x39
            i16 blend_source_animation; // 0x3a
        };
    }; // 0x08

    i16 blend_target_animation; // 0x3c
    i16 animation_index;        // 0x3e
    i16 previous_animation;     // 0x40
    i16 requested_anim;         // 0x42
    u8 blend_source_reversed;   // 0x44
    u8 blend_target_reversed;   // 0x45
    u8 current_reversed;        // 0x46
    u8 pad47[0x48 - 0x47];
    u8 b48; // 0x48
    u8 pad49[0x4a - 0x49];
    i16 overlay_animation;      // 0x4a
    f32 f4c;                    // 0x4c
    CHARACTERMODEL_s *p50;      // 0x50
    CHARACTERDATA *p54;         // 0x54
    u16 facing_angle;           // 0x58
    u16 movement_facing_angle;  // 0x5a
    nuvec_s position;           // 0x5c
    nuvec_s velocity;           // 0x68
    nuvec_s previous_velocity;  // 0x74
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s v98;                // 0x98
    f32 scaled_radius;          // 0xa4
    f32 scale;                  // 0xa8
    f32 collision_radius;       // 0xac
    f32 collision_height;       // 0xb0
    f32 scaled_height;          // 0xb4
    numtx_s world;              // 0xb8
    numtx_s shadow_matrix;      // 0xf8
    numtx_s reflected_matrix;   // 0x138
    nuvec_s collision_min;      // 0x178
    nuvec_s collision_max;      // 0x184
    nuvec_s upper_position;     // 0x190
    nuvec_s lower_position;     // 0x19c
    nuvec_s collision_origin;   // 0x1a8
    nuvec_s last_safe_position; // 0x1b4
    nuvec_s v1c0;               // 0x1c0
    nuvec_s respawn_position;   // 0x1cc
    f32 respawn_timer;          // 0x1d8
    f32 radius;                 // 0x1dc
    f32 height;                 // 0x1e0
    u8 pad1e4[0x1e8 - 0x1e4];
    u64 collide_mask; // 0x1e8
    u64 collide_with; // 0x1f0

    union {
        u32 flags1f8; // 0x1f8
        u8 b1f8;      // 0x1f8 low byte

        struct {
            u32 b1f8_0 : 1; // 0x1f8 bit 0
            u32 : 9;
            u32 creature : 1; // 0x1f8 bit 10
            u32 b1f8_11 : 1;  // 0x1f8 bit 11
            u32 : 6;
            u32 network_controlled : 1; // 0x1f8 bit 18
        };
    }; // 0x1f8

    union {
        u32 flags1fc; // 0x1fc

        struct {
            u8 : 7;
            u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
        };

        // low byte; bit 7 = active player (PlayerIdToGameObj)
        u8 b1fc;

        struct {
            u32 b1fc_0 : 1;    // 0x1fc bit 0
            u32 dont_push : 1; // 0x1fc bit 1
            u32 b1fc_2 : 1;    // 0x1fc bit 2
            u32 b1fc_3 : 1;    // 0x1fc bit 3
            u32 b1fc_4 : 1;    // 0x1fc bit 4
            u32 : 1;
            u32 b1fc_6 : 1;              // 0x1fc bit 6
            u32 player_active : 1;       // 0x1fc bit 7
            u32 ai_override_control : 1; // 0x1fc bit 8
            u32 b1fc_9 : 1;              // 0x1fc bit 9
            u32 : 2;
            u32 is_character : 1; // 0x1fc bit 12
            u32 b1fc_13 : 1;      // 0x1fc bit 13
            u32 jumping : 1;      // 0x1fc bit 14
            u32 : 1;
            u32 b1fc_16 : 1; // 0x1fc bit 16
            u32 b1fc_17 : 1; // 0x1fc bit 17
        };
    }; // 0x1fc

    nuvec_s v200; // 0x200
    u8 pad20c[0x218 - 0x20c];
    f32 previous_floor_height;         // 0x218
    f32 f21c;                          // 0x21c
    f32 water_height;                  // 0x220
    f32 f224;                          // 0x224
    f32 velocity_magnitude;            // 0x228
    f32 horizontal_velocity_magnitude; // 0x22c
    f32 view_distance;                 // 0x230
    f32 hear_distance;                 // 0x234
    f32 max_view_height;               // 0x238
    f32 min_view_height;               // 0x23c
    f32 ai_visibility_extension;       // 0x240
    u16 pitch_angle;                   // 0x244
    u16 movement_angle;                // 0x246
    u16 roll_angle;                    // 0x248
    i16 supporting_platform_id;        // 0x24a
    char b24c;                         // 0x24c
    i8 ground_flags;                   // 0x24d
    u8 previous_ground_flags;          // 0x24e
    i8 ground_layer;                   // 0x24f
    i8 b250;                           // 0x250
    i8 surface;                        // 0x251
    u8 is_underwater;                  // 0x252
    u8 intersects_water;               // 0x253
    u8 b254;                           // 0x254
    u8 effect_flags;                   // 0x255
    u8 pad256[0x257 - 0x256];
    char b257;    // 0x257
    u8 b258;      // 0x258
    u8 object_id; // 0x259
    u8 pad25a[0x25e - 0x25a];
    u16 collision_priority;          // 0x25e
    u16 resolved_collision_priority; // 0x260
    u8 pad262[0x264 - 0x262];
    u32 u264;                     // 0x264
    u64 collision_exclusion_bits; // 0x268

    union {
        u64 awareness; // 0x270, bit per object (RemoveGameObject)

        struct {
            i32 awareness_lo; // 0x270
            i32 awareness_hi; // 0x274
        };
    }; // 0x270

    u64 area_mask;           // 0x278
    f32 idle_total_time;     // 0x280
    f32 idle_time;           // 0x284
    f32 idle_end_time;       // 0x288
    i16 idle_animation;      // 0x28c
    i16 last_idle_animation; // 0x28e

    union {
        u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s

        struct {
            u32 u290;          // 0x290
            u8 *script294;     // 0x294
            void *ai_state;    // 0x298
            void *action_node; // 0x29c
            void *next_state;  // 0x2a0
            f32 f2a4;          // 0x2a4
            u8 pad2a8[0x2b4 - 0x2a8];
            f32 script_timer; // 0x2b4
            u8 pad2b8[0x2e4 - 0x2b8];
            u32 active_refs[4];                      // 0x2e4
            u32 u2f4;                                // 0x2f4
            u8 action_data_1;                        // 0x2f8
            u8 action_data_2;                        // 0x2f9
            u16 action_data_6;                       // 0x2fa
            void *action_data_3;                     // 0x2fc
            f32 action_data_4;                       // 0x300
            f32 action_data_5;                       // 0x304
            nuvec_s script_action_position;          // 0x308
            AIPATHINFO script_destination_path_info; // 0x314
            f32 action_timer;                        // 0x330
            i32 ai_area;                             // 0x334
            void *ai_locator;                        // 0x338
            void *locator_set;                       // 0x33c
            u8 pad340[0x344 - 0x340];
            u8 creature_set; // 0x344
            u8 pad345[0x358 - 0x345];
            void *takeover_script_link;             // 0x358
            void *alternate_processor;              // 0x35c
            GameObject_s *ai_owner;                 // 0x360 (process290 + 0xd0), AddGameObject
            GameObject_s *nearest_opponent;         // 0x364
            f32 nearest_opponent_metric;            // 0x368
            GameObject_s *pending_nearest_opponent; // 0x36c
            f32 pending_nearest_metric;             // 0x370
            GameObject_s *ai_opponent;              // 0x374
            f32 ai_opponent_metric;                 // 0x378
            GameObject_s *pending_opponent;         // 0x37c
            f32 pending_opponent_metric;            // 0x380
            GameObject_s *dont_avoid_character;     // 0x384
            nuvec_s creature_origin;                // 0x388
            nuvec_s movement_destination;           // 0x394
            f32 movement_stopping_distance;         // 0x3a0
            nuvec_s movement_position;              // 0x3a4
            f32 mover_height;                       // 0x3b0
            i16 s3b4;                               // 0x3b4, ResetPlayerAI: -1
            i16 s3b6;                               // 0x3b6, ResetPlayerAI: -1
            i16 s3b8;                               // 0x3b8, ResetPlayerAI: -1
            u8 pad3ba[0x3c0 - 0x3ba];
            u64 route_mask; // 0x3c0
        };
    }; // 0x290

    u8 b3c8;             // 0x3c8
    u8 path_update_flag; // 0x3c9
    u8 pad3ca[0x3cc - 0x3ca];
    u8 b3cc;               // 0x3cc
    u8 b3cd;               // 0x3cd
    u8 b3ce;               // 0x3ce
    u8 goal_speed_mode;    // 0x3cf
    u8 control_rotational; // 0x3d0
    u8 pad3d1[0x3d4 - 0x3d1];
    struct AIGROUP_s *group; // 0x3d4
    u8 group_member_index;   // 0x3d8
    u8 group_column;         // 0x3d9
    u8 group_row;            // 0x3da
    u8 pad3db[0x3dc - 0x3db];
    nuvec_s v3dc; // 0x3dc

    union {
        struct {
            struct AIPATH_s *path;               // 0x3e8
            struct AIPATHCNX_s *path_connection; // 0x3ec
            u8 path_direction;                   // 0x3f0
            u8 pad3f1[0x3f6 - 0x3f1];
            u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
        };

        AIPATHINFO path_info; // 0x3e8
    }; // 0x3e8

    nuvec_s last_path_position;         // 0x404
    void *current_path_node;            // 0x410
    f32 movement_instruction_parameter; // 0x414
    struct AIPATHNODE_s *path_target;   // 0x418
    void *movement_target;              // 0x41c
    f32 antinode_timer;                 // 0x420
    void *p424;                         // 0x424
    void *p428;                         // 0x428
    nuvec_s right_diversion;            // 0x42c
    nuvec_s left_diversion;             // 0x438
    void *respawn_locator;              // 0x444
    nuvec_s fallback_destination;       // 0x448
    f32 fallback_stopping_distance;     // 0x454
    f32 movement_parameter;             // 0x458
    u8 pad45c[0x460 - 0x45c];
    AIPATHINFO fallback_path_info; // 0x460
    nuvec_s *look_target;          // 0x47c

    union {
        u32 flags480; // 0x480

        struct {
            u32 b480_0 : 1; // 0x480 bit 0
            u32 : 2;
            u32 ai_following_formation : 1; // 0x480 bit 3
            u32 b480_4 : 1;                 // 0x480 bit 4
            u32 b480_5 : 1;                 // 0x480 bit 5
            u32 b480_6 : 1;                 // 0x480 bit 6
            u32 : 2;
            u32 b480_9 : 1; // 0x480 bit 9
            u32 : 1;
            u32 b480_11 : 1; // 0x480 bit 11
            u32 : 6;
            u32 zero_acceleration : 1;      // 0x480 bit 18
            u32 ai_intermediate_target : 1; // 0x480 bit 19
            u32 b480_20 : 1;                // 0x480 bit 20
            u32 : 5;
            u32 move_range_type : 2; // 0x480 bit 26-27
        };
    }; // 0x480

    u32 navigation_flags; // 0x484
    f32 move_range;       // 0x488
    u32 capabilities;     // 0x48c
    u32 u490;             // 0x490
    i32 respawn_count;    // 0x494
    f32 spawn_delay;      // 0x498
    u8 pad49c[0x4a0 - 0x49c];
    f32 time_off_path; // 0x4a0
    f32 turn_x;        // 0x4a4
    f32 turn_z;        // 0x4a8
    i32 route_count;   // 0x4ac
    u8 pad4b0[0x530 - 0x4b0];
    u8 lighting_packet; // 0x530
    u8 pad531[0x5e0 - 0x531];
    nuvec_s light_intensity[3]; // 0x5e0
    nuvec_s light_direction[3]; // 0x604
    nuvec_s light_ambient;      // 0x628
    u8 pad634[0x81c - 0x634];
    nuvec_s old_light_ambient;       // 0x81c
    nuvec_s old_light_intensity[3];  // 0x828
    nuvec_s old_light_direction[3];  // 0x84c
    SOCKPOSITION_s sock_position;    // 0x870
    nuvec_s contact_position;        // 0x8a8
    nuvec_s contact_normal;          // 0x8b4
    i8 contact_material[4];          // 0x8c0
    i32 contact_platform;            // 0x8c4
    CHARACTER_SHADOW_PACKET shadows; // 0x8c8
    PLAYERSUSPENSION suspension[4];  // 0x92c

    union {
        struct {
            // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
            nuvec_s external_force;
            // 0x958; the terrain origin in GameObjectOrigin, for one context
            nuvec_s launch_origin;
            nuvec_s v964; // 0x964
        };

        nuvec_s carry_basis[3]; // 0x94c, the held character's axes
    }; // 0x94c

    union {
        nuvec_s attach_offset; // 0x970, on a ledge or a zip line

        struct {
            u8 pad970[8];
            f32 jump_press_timer; // 0x978
        };
    }; // 0x970

    f32 f97c;                     // 0x97c
    f32 context_timer;            // 0x980
    f32 f984;                     // 0x984
    f32 context_duration;         // 0x988
    f32 airborne_action_timer;    // 0x98c
    f32 jump_start_height;        // 0x990
    GameObject_s *force_target;   // 0x994
    GIZMOBLOWUP_s *blowup_target; // 0x998
    void *p99c;                   // 0x99c
    struct PLUG_s *plug_target;   // 0x9a0
    void *p9a4;                   // 0x9a4

    union {
        void *context_object;           // 0x9bc, what the context is about
        struct ATTRACTO_s *attracto;    // 0x9bc
        struct DETONATOR_s *detonator;  // 0x9bc
        struct GIZMOBLOWUP_s *blowup;   // 0x9bc
        struct GIZPANEL_s *gizpanel;    // 0x9bc
        struct GIZDIG_s *context_dig;   // 0x9bc
        struct GIZOBSTACLE_s *obstacle; // 0x9bc
        PLAYERITEM_s *item;             // 0x9bc
        struct PART_s *part;            // 0x9bc
        struct SPINNER_s *spinner;      // 0x9bc
        struct GRAPPLE_s *grapple;      // 0x9bc
        struct LEDGE_s *ledge;          // 0x9bc
        struct LEVER_s *lever;          // 0x9bc
        struct SIGNAL_s *signal;        // 0x9bc
        struct TECHNO_s *techno;        // 0x9bc
        struct TIGHTROPE_s *tightrope;  // 0x9bc
        struct TUBE_s *tube;            // 0x9bc
        struct ZIPUP_s *zipup;          // 0x9bc
        nuvec_s *big_jump_destination;  // 0x9bc, StartBigJump
    }; // 0x9a8

    i32 i9ac;                 // 0x9ac
    void *p9b0;               // 0x9b0
    u16 saved_pitch;          // 0x9b4
    u16 start_angle;          // 0x9b6
    u16 saved_roll;           // 0x9b8
    i16 context_animation;    // 0x9ba
    i16 s9bc;                 // 0x9bc
    u8 b9be;                  // 0x9be
    u8 turn_direction;        // 0x9bf
    u8 input_latched;         // 0x9c0
    u8 landing_followup;      // 0x9c1
    u8 b9c2;                  // 0x9c2
    u8 context_phase;         // 0x9c3
    u8 big_jump_animation;    // 0x9c4
    char character_context;   // 0x9c5
    u8 b9c6;                  // 0x9c6
    char special_move;        // 0x9c7
    u8 action_movement_state; // 0x9c8
    u8 jump_sequence;         // 0x9c9
    u8 b9ca;                  // 0x9ca
    i8 hit_variant;           // 0x9cb

    union {
        u32 context_variant_flags; // 0x9e4
        u8 b9e4;                   // 0x9e4 low byte

        struct {
            u8 pad9e4[2];
            u8 b9e6; // 0x9e6
        };

        struct {
            u32 b9e4_0 : 1; // 0x9e4 bit 0
            u32 : 2;
            u32 smashed : 1;         // 0x9e4 bit 3
            u32 b9e4_4 : 1;          // 0x9e4 bit 4
            u32 on_zipup : 1;        // 0x9e4 bit 5
            u32 hit_done : 1;        // 0x9e4 bit 6
            u32 facing_reversed : 1; // 0x9e4 bit 7
            u32 b9e4_8 : 1;          // 0x9e4 bit 8
            u32 grabbing : 1;        // 0x9e4 bit 9
            u32 b9e4_10 : 1;         // 0x9e4 bit 10
            u32 : 9;
            u32 placed : 1;  // 0x9e4 bit 20
            u32 b9e4_21 : 1; // 0x9e4 bit 21
            u32 : 1;
            u32 end_right : 1; // 0x9e4 bit 23
            u32 end_left : 1;  // 0x9e4 bit 24
            u32 b9e4_25 : 1;   // 0x9e4 bit 25
            u32 : 4;
            u32 b9e4_30 : 1; // 0x9e4 bit 30
        };

        struct {
            u32 : 23;
            u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
        };
    }; // 0x9cc

    f32 f9d0;  // 0x9d0
    char b9d4; // 0x9d4

    union {
        u8 tag_flags; // 0x9ed

        struct {
            u8 b9ed_lo : 1;
            u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
            u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
            u8 b9ed_3 : 1;       // 0x9ed bit 3
        };
    }; // 0x9d5

    u8 pad9d6[0x9d7 - 0x9d6];
    u8 b9d7;                              // 0x9d7
    GameObject_s *pending_tag_target;     // 0x9d8
    SOCKROT_s sock_angles;                // 0x9dc
    char mini_anim_packet[0xb10 - 0x9f8]; // 0x9e0
    nulisthdr_s free_items;               // 0xaf8
    nulisthdr_s items;                    // 0xb00
    PLAYERITEM_s *current_item;           // 0xb08
    void *item_aim_target;                // 0xb0c
    u8 item_aim_type;                     // 0xb10
    u8 padb11[0xb14 - 0xb11];
    nuvec_s hand_position;  // 0xb14
    u64 carried_item_flags; // 0xb20
    u64 held_item_flags;    // 0xb28

    union {
        u64 ub48; // 0xb48, Condition_GotGun

        struct {
            u32 ub48_lo; // 0xb48
            u32 ub48_hi; // 0xb4c
        };
    }; // 0xb30

    u16 plug_flags;                   // 0xb38
    u16 sb52;                         // 0xb3a
    i16 sb54;                         // 0xb3c
    u8 bb56;                          // 0xb3e
    u8 bb57;                          // 0xb3f
    nuvec_s glow_position;            // 0xb40
    void *glow_object;                // 0xb4c
    void *glow_pending;               // 0xb50
    f32 glow_alpha;                   // 0xb54
    f32 glow_target;                  // 0xb58
    f32 glow_recovery;                // 0xb5c
    f32 glow_radius;                  // 0xb60
    f32 glow_hold;                    // 0xb64
    i16 glow_model;                   // 0xb68
    u8 glow_kind;                     // 0xb6a
    u8 glow_pending_kind;             // 0xb6b
    f32 fb84;                         // 0xb6c
    struct COINPACKET_s *coin_packet; // 0xb70
    void *los_info;                   // 0xb74
    u8 padb78[0xb7c - 0xb78];
    void *pb94;                        // 0xb7c
    numtx_s locator_matrices[20];      // 0xb80
    numtx_s vehicle_orientation;       // 0x1080
    f32 f10c0;                         // 0x10c0
    f32 f10c4;                         // 0x10c4
    f32 f10c8;                         // 0x10c8
    nuvec_s weapon_shake;              // 0x10cc
    nuvec_s camera_screen_position;    // 0x10d8
    nuvec_s last_safe_camera_position; // 0x10e4
    nuvec_s attack_target_position;    // 0x10f0
    nuvec_s attack_target_velocity;    // 0x10fc
    nuvec_s suspension_normal;         // 0x1108
    GAMEPAD_s *p1114;                  // 0x1114
    SOCKPOSITION_s *previous_sock;     // 0x1118
    u8 pad111c[0x1120 - 0x111c];
    struct PART_s *incoming_part;    // 0x1120
    struct PART_s *blocked_part;     // 0x1124
    struct PART_s *force_throw_part; // 0x1128
    struct SUIT_s *p112c;            // 0x112c
    struct BATARANG_s *batarang;     // 0x1130
    struct TORPEDOPACKET_s *torpedo; // 0x1134
    GameObject_s *target1138;        // 0x1138
    u8 pad113c[0x1140 - 0x113c];
    GameObject_s *p1140;           // 0x1140
    GameObject_s *last_takeover;   // 0x1144
    GameObject_s *coupled_trailer; // 0x1148
    i32 i114c;                     // 0x114c
    i32 link_locator;              // 0x1150
    i32 own_link_locator;          // 0x1154
    u8 pad1158[0x1168 - 0x1158];
    GameObject_s *block_attacker;            // 0x1168
    GameObject_s *incoming_melee;            // 0x116c
    GameObject_s *incoming_special;          // 0x1170
    struct bolt_s *incoming_bolt;            // 0x1174
    struct bolt_s *blocked_bolt;             // 0x1178
    i32 i117c;                               // 0x117c
    GameObject_s *force_throw_target;        // 0x1180
    GameObject_s *airborne_collision_target; // 0x1184
    GameObject_s *force_action_target;       // 0x1188
    f32 ground_contact_grace_timer;          // 0x118c
    f32 jump_reentry_timer;                  // 0x1190
    f32 airborne_input_timer;                // 0x1194
    f32 f1198;                               // 0x1198
    f32 f119c;                               // 0x119c
    f32 communicate_blend;                   // 0x11a0
    f32 weapon_scale;                        // 0x11a4
    f32 weapon_scale_rate;                   // 0x11a8
    f32 sabre_collision_radius;              // 0x11ac
    f32 delayed_turn_timer;                  // 0x11b0
    f32 combo_input_timer;                   // 0x11b4
    u8 pad11b8[0x11bc - 0x11b8];
    f32 f11bc; // 0x11bc
    u8 pad11c0[0x11c8 - 0x11c0];
    f32 f11c8;              // 0x11c8
    f32 jump_variant_timer; // 0x11cc
    f32 jump_chain_timer;   // 0x11d0
    u8 pad11d4[0x11dc - 0x11d4];
    f32 directional_seek_multiplier; // 0x11dc
    u8 pad11e0[0x11e4 - 0x11e0];
    f32 terrain_origin_floor_offset; // 0x11e4
    f32 f11e8;                       // 0x11e8
    f32 fall_recovery_timer;         // 0x11ec
    f32 nearby_floor_distance;       // 0x11f0
    f32 f11f4;                       // 0x11f4
    f32 f11f8;                       // 0x11f8
    f32 fall_animation_timer;        // 0x11fc
    f32 panel_delay;                 // 0x1200
    f32 fall_hover_height;           // 0x1204
    f32 f1208;                       // 0x1208
    f32 f120c;                       // 0x120c
    u8 pad1210[0x1214 - 0x1210];
    f32 f1214;               // 0x1214
    f32 f1218;               // 0x1218
    f32 thrust_effect_scale; // 0x121c
    f32 takeover_timer;      // 0x1220
    f32 f1224;               // 0x1224
    f32 f1228;               // 0x1228
    f32 boundary_turn_timer; // 0x122c
    f32 f1230;               // 0x1230
    f32 f1234;               // 0x1234
    f32 f1238;               // 0x1238
    f32 powerup_time;        // 0x123c
    f32 f1240;               // 0x1240
    f32 f1244;               // 0x1244
    u8 pad1248[0x1250 - 0x1248];
    f32 f1250;                   // 0x1250
    f32 f1254;                   // 0x1254
    nuvec_s reset_velocity;      // 0x1258
    i32 dynamic_light_id;        // 0x1264
    GameObjectLight_s lights[2]; // 0x1268
    u16 force_heading;           // 0x12c0
    u16 current_input_angle;     // 0x12c2
    u16 previous_boundary_angle; // 0x12c4
    i16 s12c6;                   // 0x12c6
    i16 alternate_animation;     // 0x12c8
    i16 s12ca;                   // 0x12ca
    i16 s12cc;                   // 0x12cc
    u16 movement_lean_angle;     // 0x12ce
    i16 secondary_lean_angle;    // 0x12d0
    u16 tertiary_lean_angle;     // 0x12d2
    u16 looping_sfx;             // 0x12d4

    union {
        u32 flags130c; // 0x130c
        u8 b130c;      // 0x130c low byte

        struct {
            u32 : 5;
            u32 update_skipped : 1; // 0x130c bit 5
            u32 : 1;
            u32 force_choke : 1;     // 0x130c bit 7
            u32 force_lightning : 1; // 0x130c bit 8
            u32 force_take_over : 1; // 0x130c bit 9
            u32 force_highlight : 1; // 0x130c bit 10
            u32 : 8;
            u32 weapon_animation : 1; // 0x130c bit 19
            u32 force_glowing : 1;    // 0x130c bit 20
        };
    }; // 0x12d6

    union {
        u32 flags1310; // 0x1310
        u8 b1310;      // 0x1310 low byte

        struct {
            u32 b1310_0 : 1; // 0x1310 bit 0
            u32 b1310_1 : 1; // 0x1310 bit 1
            u32 : 17;
            u32 hit_side : 3; // 0x1310 bit 19-21
            u32 : 1;
            u32 b1310_23 : 1; // 0x1310 bit 23
        };
    }; // 0x12da

    u8 thrust_noise[4];                      // 0x12de
    u8 blocked_attack_stage;                 // 0x12e2
    u8 block_latch;                          // 0x12e3
    u8 b12e4;                                // 0x12e4
    u8 shot_flags;                           // 0x12e5
    u8 jump_variant_state;                   // 0x12e6
    u8 weapon_scale_state;                   // 0x12e7
    u8 sabre_flags;                          // 0x12e8
    u8 sabre_damage;                         // 0x12e9
    u8 shield_hitpoints;                     // 0x12ea
    u8 shield_state;                         // 0x12eb
    u8 gun_side;                             // 0x12ec
    u8 action_suppressed;                    // 0x12ed
    u8 in_narrow_socket;                     // 0x12ee
    u8 batarang_mode;                        // 0x12ef
    u8 attack_locator;                       // 0x12f0
    u8 b12f1;                                // 0x12f1
    u8 b12f2;                                // 0x12f2
    u8 slam_effect;                          // 0x12f3
    i8 combo_style;                          // 0x12f4
    u8 raw_surface_id;                       // 0x12f5
    i8 blade_states[4];                      // 0x12f6
    f32 seek_scale133c;                      // 0x12fa
    f32 f12fe;                               // 0x12fe
    nuvec_s aim_target;                      // 0x1302
    nuvec_s previous_script_target_position; // 0x130e

    union {
        struct {
            void *movement_spline; // 0x137c
            u8 pad1380[0x1383 - 0x1380];
            u8 movement_spline_finished; // 0x1383
        };

        SPLINEPOS_s movement_spline_position; // 0x137c
    }; // 0x131a

    nuvec_s movement_spline_offset;             // 0x133a
    f32 movement_spline_lateral_speed;          // 0x1346
    nuvec_s render_offset;                      // 0x134a
    GameObject_s *fire_target13b8;              // 0x1356
    GameObject_s *takeover_target;              // 0x135a
    void (*tag_callback)(GameObject_s *object); // 0x135e
    nuvec_s *context_target_position;           // 0x1362

    union {
        u64 seen_opponents; // 0x13c8, bit per object (RemoveGameObject)

        struct {
            u32 seen_opponents_lo; // 0x13c8
            u32 seen_opponents_hi; // 0x13cc
        };
    }; // 0x1366

    union {
        u64 excluded_opponents; // 0x13d0, bit per object (RemoveGameObject)

        struct {
            u32 excluded_opponents_lo; // 0x13d0
            u32 excluded_opponents_hi; // 0x13d4
        };
    }; // 0x136e

    GameObject_s *alert_target; // 0x1376
    f32 alert_target_timer;     // 0x137a
    f32 current_speed_mul;      // 0x137e
    f32 f1382;                  // 0x1382
    f32 f1386;                  // 0x1386
    f32 run_speed_override;     // 0x138a
    f32 walk_speed_override;    // 0x138e
    f32 f1392;                  // 0x1392
    f32 f1396;                  // 0x1396
    u32 ignore_trigger_sets;    // 0x139a

    union {
        u32 flags140c; // 0x140c

        struct {
            u32 b140c_0 : 1; // 0x140c bit 0
            u32 : 7;
            u32 keep_weapon_out : 1; // 0x140c bit 8
            u32 : 4;
            u32 can_attack : 1; // 0x140c bit 13
            u32 : 1;
            u32 made_noise : 1; // 0x140c bit 15
            u32 : 2;
            u32 b140c_18 : 1; // 0x140c bit 18
            u32 : 2;
            u32 predictive_aim : 1; // 0x140c bit 21
            u32 : 2;
            u32 respawnable : 1;        // 0x140c bit 24
            u32 respawn_at_origin : 1;  // 0x140c bit 25
            u32 portal_enabled : 1;     // 0x140c bit 26
            u32 portal_update_room : 1; // 0x140c bit 27
            u32 players_only : 1;       // 0x140c bit 28
            u32 catch_up_forbidden : 1; // 0x140c bit 29
            u32 cannot_drop_in : 1;     // 0x140c bit 30
            u32 sees_hidden : 1;        // 0x140c bit 31
        };
    }; // 0x139e

    union {
        u32 flags1410; // 0x1410
        u8 b1410;      // 0x1410 low byte

        struct {
            u32 b1410_0 : 1; // 0x1410 bit 0
            u32 : 1;
            u32 prefers_players : 1; // 0x1410 bit 2
            u32 : 2;
            u32 cannot_be_seen : 1; // 0x1410 bit 5
            u32 : 2;
            u32 dont_move : 1;        // 0x1410 bit 8
            u32 dont_set_stopped : 1; // 0x1410 bit 9
            u32 : 4;
            u32 catch_up : 1;               // 0x1410 bit 14
            u32 doomed_take_damage : 1;     // 0x1410 bit 15
            u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
            u32 : 6;
            u32 out_of_view : 1;         // 0x1410 bit 23, the camera can't see it
            u32 out_of_view_settled : 1; // 0x1410 bit 24
            u32 b1410_25 : 1;            // 0x1410 bit 25
            u32 invulnerable : 1;        // 0x1410 bit 26
            u32 : 1;
            u32 not_with_party : 1; // 0x1410 bit 28
        };

        struct {
            u32 flags1410_lo : 15;
        };
    }; // 0x13a2

    union {
        u32 flags1414; // 0x1414
        u8 b1414;      // 0x1414 low byte

        struct {
            u8 pad1414[2];
            u8 b1416; // 0x1416
        };

        struct {
            u32 b1414_0 : 1; // 0x1414 bit 0
            u32 : 3;
            u32 can_be_carried : 1;       // 0x1414 bit 4
            u32 b1414_5 : 1;              // 0x1414 bit 5
            u32 b1414_6 : 1;              // 0x1414 bit 6
            u32 b1414_7 : 1;              // 0x1414 bit 7
            u32 no_time_based_update : 1; // 0x1414 bit 8
            u32 : 1;
            u32 awkward_shape_override : 1; // 0x1414 bit 10
            u32 b1414_11 : 1;               // 0x1414 bit 11
            u32 : 1;
            u32 ignore_slide_terrain : 1; // 0x1414 bit 13
            u32 : 1;
            u32 spline_follow_terrain : 1; // 0x1414 bit 15
            u32 use_one_at_once : 1;       // 0x1414 bit 16
            u32 : 7;
            u32 b1414_24 : 1;                  // 0x1414 bit 24
            u32 item_ignore_los : 1;           // 0x1414 bit 25
            u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
            u32 no_idle_speed : 1;             // 0x1414 bit 27
            u32 b1414_28 : 1;                  // 0x1414 bit 28
            u32 b1414_29 : 1;                  // 0x1414 bit 29
            u32 b1414_30 : 1;                  // 0x1414 bit 30
        };
    }; // 0x13a6

    union {
        u32 flags1418; // 0x1418

        struct {
            u32 b1418_0 : 1; // 0x1418 bit 0
            u32 : 1;
            u32 can_move_when_deactivated : 1; // 0x1418 bit 2
            u32 process_when_deactivated : 1;  // 0x1418 bit 3
            u32 : 3;
            u32 dont_target_others_opponent : 1; // 0x1418 bit 7
            u32 ignore_phobia : 1;               // 0x1418 bit 8
            u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
            u32 deflect_bolts : 1;               // 0x1418 bit 10
            u32 : 2;
            u32 can_be_mind_controlled : 1; // 0x1418 bit 13
            u32 b1418_14 : 1;               // 0x1418 bit 14
            u32 : 1;
            u32 b1418_16 : 1; // 0x1418 bit 16
            u32 woozy : 1;    // 0x1418 bit 17
            u32 : 3;
            u32 near_techno : 1;         // 0x1418 bit 21
            u32 whip_disabled : 1;       // 0x1418 bit 22
            u32 b1418_23 : 1;            // 0x1418 bit 23
            u32 no_object_collision : 1; // 0x1418 bit 24
            u32 : 3;
            u32 b1418_28 : 1; // 0x1418 bit 28
        };
    }; // 0x13aa

    union {
        u32 u141c;            // 0x141c, ResetPlayerAI: 0
        void *can_use_object; // 0x141c, GameObjectSetCanUse
    }; // 0x13ae

    union {
        u32 u1420; // 0x1420, ResetPlayerAI: 0

        struct {
            u8 use_action;  // 0x1420, GameObjectSetCanUse
            u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
        };
    }; // 0x13b2

    union {
        u32 u1424;                // 0x1424, ResetPlayerAI: 0
        f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
    }; // 0x13b6

    u32 u13ba;                                 // 0x13ba
    u32 invulnerable_except;                   // 0x13be
    u32 flags13c2;                             // 0x13c2
    f32 big_jump_height;                       // 0x13c6
    f32 offscreen_time;                        // 0x13ca
    struct AILOCATOR_s *doomed_escape_locator; // 0x13ce
    nuvec_s target_velocity;                   // 0x13d2
    nuvec_s surface_normal;                    // 0x13de
    nuvec_s water_normal;                      // 0x13ea
    nuvec_s facing_direction;                  // 0x13f6
    NUJOINTANIM_s joint_overrides[3];          // 0x1402
    nuvec_s *p149e;                            // 0x149e
    nuvec_s v14a2;                             // 0x14a2
    f32 f14ae;                                 // 0x14ae
    f32 f14b2;                                 // 0x14b2
    f32 bottom14b6;                            // 0x14b6
    f32 top14ba;                               // 0x14ba
    f32 f14be;                                 // 0x14be
    f32 f14c2;                                 // 0x14c2
    f32 f14c6;                                 // 0x14c6
    f32 collision_y_scale;                     // 0x14ca
    f32 f14ce;                                 // 0x14ce
    f32 death_delay;                           // 0x14d2
    f32 f14d6;                                 // 0x14d6
    f32 f14da;                                 // 0x14da
    f32 flicker_time;                          // 0x14de
    f32 camera_distance;                       // 0x14e2
    f32 shadow_opacity;                        // 0x14e6
    f32 shadow_radius;                         // 0x14ea
    f32 hover_height_override;                 // 0x14ee
    f32 scale_override;                        // 0x14f2
    f32 terrain_impact_speed;                  // 0x14f6
    f32 anim_speed_mul;                        // 0x14fa
    f32 f14fe;                                 // 0x14fe
    f32 fall_acceleration_timer;               // 0x1502
    CHARACTERDATA *hat;                        // 0x1506
    void *p150a;                               // 0x150a
    CABLE_s *cable150e;                        // 0x150e

    union {
        u32 flags1580; // 0x1580, 4 = can shoot off screen
        u8 b1580;      // 0x1580 low byte
    }; // 0x1512

    u32 u1516;             // 0x1516
    i32 shadow_joint_mask; // 0x151a
    u32 u151e;             // 0x151e

    union {
        i16 terrain_contact_mask; // 0x159c
        u8 terrain_contact[2];    // 0x159c, NewTerrainScaleYMask's hit flags
    }; // 0x1522

    u16 shadow_pitch;            // 0x1524
    u16 shadow_roll;             // 0x1526
    u16 surface_pitch;           // 0x1528
    u16 surface_roll;            // 0x152a
    u16 tilt_target_pitch;       // 0x152c
    u16 tilt_target_roll;        // 0x152e
    u16 previous_movement_angle; // 0x1530
    u16 s1532;                   // 0x1532
    u8 b1534;                    // 0x1534
    u8 b1535;                    // 0x1535
    i16 character_id;            // 0x1536
    i16 route_character_id;      // 0x1538
    i16 route_item_index;        // 0x153a
    i16 room;                    // 0x153c
    i16 s153e;                   // 0x153e
    i16 excluded_platform_id;    // 0x1540
    i16 platform_id;             // 0x1542

    union {
        u8 ai_frame_event; // 0x15be

        struct {
            u8 b15be_0 : 1; // 0x15be bit 0
            u8 b15be_1 : 1; // 0x15be bit 1
        };
    }; // 0x1544

    u8 dont_draw_frames;                         // 0x1545
    u8 contact_count;                            // 0x1546
    u8 b1547;                                    // 0x1547
    u8 b1548;                                    // 0x1548
    u8 reflection_enabled;                       // 0x1549
    u8 reflection_active;                        // 0x154a
    u8 b154b;                                    // 0x154b
    u8 hitpoints;                                // 0x154c
    i8 current_hp;                               // 0x154d
    u8 b154e;                                    // 0x154e
    u8 attack_override;                          // 0x154f
    u8 b1550;                                    // 0x1550
    u8 b1551;                                    // 0x1551
    u8 b1552;                                    // 0x1552
    u8 route_search_index;                       // 0x1553
    i16 safe_platform_id;                        // 0x1554
    struct AIPATHCNXHELPER_s *path_helper;       // 0x1556
    f32 f155a;                                   // 0x155a
    struct AIPATHNODE_s *previous_path_target;   // 0x155e
    nuvec_s v1562;                               // 0x1562
    GameObject_s *opponent;                      // 0x156e
    GameObject_s *last_attacker;                 // 0x1572
    u32 u1576;                                   // 0x1576
    void (*move_callback)(GameObject_s *object); // 0x157a
    u32 u157e;                                   // 0x157e
    f32 ai_elapsed_time;                         // 0x1582
    nuvec_s saved_position;                      // 0x1586
    f32 f1592;                                   // 0x1592
    struct GIZFORCE_s *gizforce_target;          // 0x1596
    struct GIZDIG_s *dig;                        // 0x159a
    void *gizforce_target_object;                // 0x159e
    struct AITRIGGERSET_s *active_trigger_set;   // 0x15a2
    i16 idle_anim;                               // 0x15a6
    i16 s15a8;                                   // 0x15a8
    i16 walk_anim;                               // 0x15aa
    i16 run_anim;                                // 0x15ac
    i16 weapon_anim;                             // 0x15ae
    i16 s15b0;                                   // 0x15b0
    i16 shoot_anim;                              // 0x15b2
    i16 s15b4;                                   // 0x15b4
    i16 s15b6;                                   // 0x15b6
    i16 s15b8;                                   // 0x15b8
    i16 jump_animation;                          // 0x15ba
    i16 land_animation;                          // 0x15bc
    u16 s15be;                                   // 0x15be
};
struct AISYS_s;
void ReleaseTakeOver(GameObject_s *obj, i32 a);

// from lb1 batman/unk_00481b80.cpp
void GizActions_CanTakeOver(GIZFLOW *flow, FLOWBOX *box, char **params, int count) {
    i32 can_take_over = 1;
    i32 disable = 0;
    GameObject_s *obj = 0;
    for (i32 index = 0; index < count; ++index) {
        WORLDINFO_s *value = (WORLDINFO_s *)NuStrIStr(params[index], "name");
        if (value != 0) {
            obj = (struct GameObject_s *)GetNamedGameObject((struct AISYS_s *)WORLD->ai_sys, (char *)value + 5);
        }
        if (NuStrICmp(params[index], "TRUE") == 0) {
            can_take_over = 1;
        }
        if (NuStrICmp(params[index], "FALSE") == 0) {
            can_take_over = 0;
        }
        if (NuStrICmp(params[index], "Disable") == 0) {
            disable = 1;
        }
    }
    if (obj != 0) {
        if (disable != 0 && obj->p1140 != 0) {
            ReleaseTakeOver(obj, 0);
        }
        if (can_take_over == 0) {
            if ((struct GRABBERSYS_s *)WORLD->grabber != 0) {
                ((struct GRABBERSYS_s *)WORLD->grabber)->active = 0;
            }
        } else {
            if ((struct GRABBERSYS_s *)WORLD->grabber != 0) {
                ((struct GRABBERSYS_s *)WORLD->grabber)->active = 1;
            }
        }
    }
}

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

void Rail_SetRailSpecial(struct EntryList00632630 *list, i32 index, u32 *pos);
void Rail_SetJump(struct List006326a0 *list, i32 index, i32 on);

// from lb1 legogame/unk_00481b80.cpp
void GizActions_SetRailSpecial(void *flow, void *box, char **params, i32 count) {
    char *name = 0;
    i32 player_id = -1;
    char *world = (char *)WorldInfo_CurrentlyActive();
    char jump = 0;
    nuhspecial_s special;
    for (i32 i = 0; i < count; i++) {
        char *s = NuStrIStr(params[i], "playerid");
        if (s != 0) {
            s += NuStrLen("playerid") + 1;
            player_id = NuAToI(s);
        } else if ((s = NuStrIStr(params[i], "special")) != 0) {
            i32 len = NuStrLen("special");
            name = s + len + 1;
            void *scene = *(void **)(world + 0x140);
            NuSpecialFind((NUGSCN *)scene, &special, name, 0);
        } else if (NuStrICmp(params[i], "jump") == 0) {
            jump = 1;
        }
    }
    if (player_id != -1) {
        if (name != 0) {
            if (NuSpecialExistsFn(&special)) {
                *(f32 *)((char *)NuSpecialGetInstAnim(&special) + 0x4c) = 1.0f;
                Rail_SetRailSpecial((struct EntryList00632630 *)(*(void **)(world + 0x521c)), player_id, (u32 *)&special);
            } else {
                Rail_SetRailSpecial((struct EntryList00632630 *)(*(void **)(world + 0x521c)), player_id, 0);
            }
        }
        Rail_SetJump((struct List006326a0 *)(*(void **)(world + 0x521c)), player_id, jump);
    }
}

extern "C" i32 GetSfxId(const char *name);

// from lb1 legogame/unk_00481b80.cpp
void GizActions_PlaySfxInit(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    char *world = (char *)WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name");
        if (value != 0) {
            name = value + NuStrLen("name") + 1;
        }
    }
    if (name != 0) {
        i32 id = GetSfxId(name);
        if (id != -1) {
            ((u16 *)(world + 0x2aec))[id / 16] |= 1 << (id % 16);
        }
    }
}
