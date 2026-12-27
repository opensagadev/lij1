// legogame/aiactions_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>

i32 StunGameObject(GameObject_s *target, GameObject_s *by, f32 time, i32 flags);

extern "C" i32 (*LevelCharacterGlobalIDFn)(i32 id);

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

extern "C" GameObject_s *Player[8];

i32 SuperCarry_Carrying(GameObject_s *object);

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);
struct WORLDINFO_s;

typedef i16 (*GlobalTypeFn_lb1x0045c1d0)(i16 id);

// from saga-pc legogame/gameaiscript.cpp
struct gameobject_s;

typedef struct zipup_s ZIPUP;

struct zipup_s {   // size 0x7c
    char name[16]; // 0x00

    union { // size 0x24
        NUVEC endpoints[3];

        struct {                  // size 0x24
            NUVEC lower_position; // 0x10
            NUVEC hook_origin;    // 0x1c
            NUVEC upper_position; // 0x28
        };
    }; // 0x10

    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    NUVEC hook_position;           // 0x38
    NUVEC rider_start_offset;      // 0x44
    NUVEC rider_target_position;   // 0x50
    struct gameobject_s *occupant; // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 unknown_66[2];              // 0x66

    union { // size 0x2
        u16 flags_word;

        struct {              // size 0x2
            u8 flags;         // 0x68
            u8 runtime_flags; // 0x69
        };

        struct {            // size 0x2
            u16 bit_01 : 1; // 0x68:0
            u16 bit_02 : 1; // 0x68:1
            u16 bit_04 : 1; // 0x68:2
            u16 bit_08 : 1; // 0x68:3
            u16 bit_10 : 1; // 0x68:4
            u16 bit_20 : 1; // 0x68:5
        } config;

        struct {                  // size 0x2
            u16 unknown_bits : 6; // 0x68:0
            u16 active : 1;       // 0x68:6
            u16 visible : 1;      // 0x68:7
        };
    }; // 0x68

    u8 unknown_6a[2]; // 0x6a

    union { // size 0x10

        struct {                         // size 0x10
            f32 lower_ground_height;     // 0x6c
            f32 upper_ground_height;     // 0x70
            u16 lower_ground_x_rotation; // 0x74
            u16 upper_ground_x_rotation; // 0x76
            u16 lower_ground_z_rotation; // 0x78
            u16 upper_ground_z_rotation; // 0x7a
        };

        struct {                       // size 0x10
            f32 ground_heights[2];     // 0x6c
            u16 ground_x_rotations[2]; // 0x74
            u16 ground_z_rotations[2]; // 0x78
        };
    }; // 0x6c
};

extern "C" struct AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);

struct AILOCATOR_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u16 angle;        // 0x1c
    u8 pad1e[2];
    AIPATHINFO path_info; // 0x20
    u8 pad3c[0x44 - 0x3c];
};

struct AISysPathSys_s {
    u8 pad0[8];
    AIPATH_s *active_path; // 0x08
};

struct AssignLocatorAISys_s {
    u8 pad0[0x21c];
    AISysPathSys_s *path_sys; // 0x21c
    u8 pad220[0x234 - 0x220];
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
};

struct GFPPacket {
    u8 pad0[0xd0];
    u8 *owner;
    u8 pad1[0x13f - 0xd4];
    u8 goal_speed[0x45];
    f32 param;
};

struct GFPProc {
    u8 pad0[0x68];
    u8 data1;
    u8 data2;
    u8 pad6a[2];
    void *data3;
};

#define packet ((GFPPacket *)packet_)
#define processor ((GFPProc *)processor_)
#undef packet
#undef processor

struct Unk00469060Info {
    char pad0[4];
    i32 type;
};

struct Unk00469060Node {
    char pad0[8];
    char **args;
    i32 argc;
    Unk00469060Info *info;
    NULISTHDR inner;
};

extern "C" void AddLevSfx(WORLDINFO_s *a, nuvec_s *b, char *s, i32 c);

extern "C" i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

void GameAIScriptAddLevelSfx(i32 a, NULISTHDR *list) {
    if (list == NULL) {
        return;
    }
    NULISTLNK *outer = NuLinkedListGetHead(list);
    while (outer != NULL) {
        NULISTLNK *mid = NuLinkedListGetHead((NULISTHDR *)((char *)outer + 0x14));
        while (mid != NULL) {
            NULISTHDR *h = (NULISTHDR *)((char *)mid + 0x10);
            Unk00469060Node *n = (Unk00469060Node *)NuLinkedListGetHead(h);
            while (n != NULL) {
                if (n->info != NULL && n->info->type == (i32)Action_PlaySfx) {
                    for (i32 i = 0; i < n->argc; i++) {
                        char *s = NuStrIStr(n->args[i], "name=");
                        if (s != NULL) {
                            AddLevSfx((WORLDINFO_s *)a, 0, s + 5, -1);
                        }
                    }
                }
                n = (Unk00469060Node *)NuLinkedListGetNext(h, (NULISTLNK *)n);
            }
            mid = NuLinkedListGetNext((NULISTHDR *)((char *)outer + 0x14), mid);
        }
        outer = NuLinkedListGetNext(list, outer);
    }
}

i32 Action_StunOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 stun_flags = 0;
    f32 stun_time = 5.0f;
    GameObject_s *self = packet->pd0->obj;
    GameObject_s *target = packet->pe4->obj;
    char *s;
    i32 i;
    if (argc > 0) {
        for (i = 0; i < argc; i++) {
            if ((s = NuStrIStr(args[i], "stun_time")) != NULL) {
                s += NuStrLen("stun_time") + 1;
                stun_time = AIParamToFloatEx(packet, process, s);
            } else if (NuStrIStr(args[i], "stun_player")) {
                stun_flags |= 0x80000;
            } else if (NuStrIStr(args[i], "nearest")) {
                target = packet->pd4->obj;
            }
        }
    }
    StunGameObject(target, self, stun_time, stun_flags);
    return 1;
}

void SuperCarry_Release(GameObject_s *object);

i32 Action_ForceDropSuperCarryItems(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                    f32 time) {
    for (i32 i = 0; i < 2; i++) {
        if (Player[i] != 0 && (((u8 *)Player[i])[0x1fc] & 0x80) && SuperCarry_Carrying(Player[i]) != 0) {
            SuperCarry_Release(Player[i]);
        }
    }
    return 1;
}

extern i32 party_cant_be_under_cover;

i32 Action_PartyCanBeUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        party_cant_be_under_cover = 0;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                party_cant_be_under_cover = 1;
            }
        }
    }
    return 1;
}

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
struct sGizFlockAntinode;

sGizFlockAntinode *GizFlock_FindAntinodeByName(const char *name);

void GizFlock_ActivateAntinode(sGizFlockAntinode *antinode, u32 active);

i32 Action_SetFlockAntinodeActive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                  f32 time) {
    if (argc != 0) {
        sGizFlockAntinode *antinode = 0;
        u32 active = 1;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                s += NuStrLen("name=");
                antinode = GizFlock_FindAntinodeByName(s);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                active = 0;
            }
        }
        if (antinode != 0) {
            GizFlock_ActivateAntinode(antinode, active);
        }
    }
    return 1;
}
struct GIZMOBLOWUP_s;

void SuperCarry_BlowUp(GIZMOBLOWUP_s *blowup, i32 flags);

i32 Action_BlowupSuperCarryItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GIZMOBLOWUP_s *blowup = 0;
    i32 blowup_flags = 0;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "blowup_name=");
            if (s != 0) {
                s += NuStrLen("blowup_name=");
                blowup = GizmoBlowUp_FindByName(WORLD, s);
            } else if (NuStrIStr(args[i], "debris") != 0) {
                blowup_flags |= 1;
            } else if (NuStrIStr(args[i], "parts") != 0) {
                blowup_flags |= 2;
            }
        }
        if (blowup != 0) {
            SuperCarry_BlowUp(blowup, blowup_flags);
        }
    }
    return 1;
}

extern i32 g_unk0090d674;
extern i32 g_unk0090d678;

i32 Action_SetGenericGoon(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 type = -1;
    i32 no_gun = 0;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "type=");
            if (s != 0) {
                s += NuStrLen("type=");
                if (LevelCharacterTypeIDFn != 0 && LevelCharacterGlobalIDFn != 0) {
                    type = LevelCharacterTypeIDFn(s);
                    if (type != 0xff) {
                        type = LevelCharacterGlobalIDFn(type);
                    }
                }
            } else if (NuStrICmp(args[i], "no_gun") == 0) {
                no_gun = 1;
            }
        }
        if (no_gun != 0) {
            g_unk0090d678 = type;
        } else {
            g_unk0090d674 = type;
        }
    }
    return 1;
}

i32 Action_CanUseSupercarry(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 duration = 1000000000.0f;
    GameObject_s *obj = 0;
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0 && flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "time=");
            if (s != 0) {
                s += NuStrLen("time=");
                duration = AIParamToFloatEx(packet, process, s);
            } else if (NuStrICmp(args[i], "false") == 0) {
                duration = 0.0f;
            }
        }
        if (packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        if (duration == 0.0f) {
            GameObjectSetCanUse(obj, 0, 0, 0, 0.0f);
        } else {
            GameObjectSetCanUse(obj, 0, 8, 0, duration);
        }
    }
    return 1;
}

struct AIPATHNODE_s {
    char *name;  // 0x00
    nuvec_s pos; // 0x04
    u8 pad10[0x2a - 0x10];
    u8 on_platform; // 0x2a
    u8 pad2b[0x40 - 0x2b];
    nuhspecial_s platform; // 0x40
    nuvec_s platform_pos;  // 0x4c, pos in the platform's space
    u8 pad58[0x5c - 0x58];
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATH_s *path, char *name);

void AIPathNodeUpdatePos(AISYS_s *sys, AIPATH_s *path, AIPATHNODE_s *node);

i32 Action_MoveNode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 x = 1000000000.0f;
    f32 y = 1000000000.0f;
    f32 z = 1000000000.0f;
    AIPATHNODE_s *node = 0;
    if (flags != 0) {
        AssignLocatorAISys_s *ai = (AssignLocatorAISys_s *)sys;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "node=");
            if (s != 0) {
                node = AIPathFindNode(sys, ai->path_sys->active_path, s + 5);
            } else if ((s = NuStrIStr(args[i], "x=")) != 0) {
                x = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "y=")) != 0) {
                y = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "z=")) != 0) {
                z = AIParamToFloat(process, s + 2);
            }
        }
        if (node != 0) {
            if (x != 1000000000.0) {
                node->pos.x = x;
            }
            if (y != 1000000000.0) {
                node->pos.y = y;
            }
            if (z != 1000000000.0) {
                node->pos.z = z;
            }
            AIPathNodeUpdatePos(sys, ai->path_sys->active_path, node);
        }
    }
    return 1;
}

extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *special);

i32 Action_AttachNodeToPlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    char *node_name = 0;
    char *path_name = 0;
    char *platform_name = 0;
    AIPATH_s *path = 0;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    nuhspecial_s special;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "node");
            if (s != 0) {
                node_name = s + NuStrLen("node") + 1;
            } else if ((s = NuStrIStr(args[i], "path")) != 0) {
                path_name = s + NuStrLen("path") + 1;
            } else if ((s = NuStrIStr(args[i], "platform")) != 0) {
                platform_name = s + NuStrLen("platform") + 1;
            }
        }
        if (path_name != 0) {
            path = AISysFindPath(sys, path_name);
        }
        if (node_name != 0) {
            AIPATHNODE_s *node = AIPathFindNode(sys, path, node_name);
            if (node != 0) {
                NuSpecialFind(world->scn140, &special, platform_name, 0);
                if (NuSpecialExistsFn(&special) != 0) {
                    node->platform = special;
                    node->on_platform = 1;
                    NuVecInvMtxTransform(&node->platform_pos, &node->pos, NuSpecialGetMtx(&special));
                } else {
                    memset(&node->platform, 0, sizeof(node->platform));
                    node->on_platform = 0;
                }
            }
        }
    }
    return 1;
}

extern "C" i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
