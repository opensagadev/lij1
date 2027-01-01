// legogame/unk_0045bbb0.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>
#include "lb1/gameapi/gizmo_unk.h"

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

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

struct Unk00461f70Cnx {
    u8 pad00[0x10];
    u8 node_a; // 0x10
    u8 node_b; // 0x11
    u8 pad12[0x18 - 0x12];
    f32 length; // 0x18
};

struct Unk0045c920Node { // size 0x5c
    u8 pad00[0x2b];
    u8 flags; // 0x2b
    u16 goal; // 0x2c
    u8 pad2e[0x34 - 0x2e];
    Unk00461f70Cnx **cnx; // 0x34
    u8 pad38[0x5c - 0x38];
};

struct Unk0045c920Path {
    u8 pad00[0x7c];
    Unk0045c920Node *nodes; // 0x7c
    u8 pad80[4];
    u8 **routes; // 0x84
};

// from lb1 legogame/aiactions_unk.cpp
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;

extern u32 LEGO_AIPATHCNX_REQUIRESPERMISSION;

u32 AIPathParseIndyFlag(char *name);

u32 AIPathParseStarWarsFlag(char *name);

u32 AIPathParseBatmanFlag(char *name);

extern "C" i32 StartupGameFlag0;

extern "C" i32 StartupGameFlag1;

extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;

// from saga-pc legogame/gameaiscript.cpp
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

extern "C" struct AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);
extern i32 grapple_gizmotype_id;
extern i32 ledge_gizmotype_id;
struct AIPATHCNXOBS_s;
extern "C" AIPATHCNXOBS_s *AIPAthFindPathCnx(AISYS_s *sys, struct AIPATH_s *path, char *from, char *to, i32 *dir);

struct AIPATHCNXHELPER_s {
    u8 pad0[0x10];
    f32 jump_off_dy; // 0x10
};
struct AIPATHCNXHELPER_s *FUN_005c5850(struct Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d);
void AddClimbHelper(WORLDINFO_s *world_, AIPATHCNX_s *connection, struct AILOCATOR_s *locator);
void AddLedgeHelper(WORLDINFO_s *world_, struct Unk5e1f10Link *link, i32 id, i32 a, i32 b, i32 mode);

// from lb1 legogame/aiactions_unk.cpp
i32 Action_CnxHelper(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time, f32 dt) {
    f32 jump_off_dy = 0.0f;
    char *to = NULL;
    i32 both = 0;
    char *from = NULL;
    struct AIPATH_s *path = NULL;
    void *grapple = NULL;
    void *ledge1 = NULL;
    void *ledge2 = NULL;
    AILOCATOR_s *climb = NULL;
    i32 ledge_dir = -1;
    if (!first_time) {
        return 1;
    }
    for (i32 i = 0; i < param_count; i++) {
        char *value;
        if ((value = NuStrIStr(params[i], "pathname=")) != NULL) {
            path = AISysFindPath(sys, value + 9);
        } else if (NuStrIStr(params[i], "bothways") != NULL) {
            both = 1;
        } else if ((value = NuStrIStr(params[i], "from=")) != NULL) {
            from = value + NuStrLen("from=");
        } else if ((value = NuStrIStr(params[i], "to=")) != NULL) {
            to = value + NuStrLen("to=");
        } else if ((value = NuStrIStr(params[i], "jump_off_dy=")) != NULL) {
            value += NuStrLen("jump_off_dy=");
            jump_off_dy = AIParamToFloat(process, value);
        } else if ((value = NuStrIStr(params[i], "grapple=")) != NULL) {
            value += NuStrLen("grapple=");
            GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, grapple_gizmotype_id, value);
            if (gizmo != NULL) {
                grapple = gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "ledge1")) != NULL) {
            value += NuStrLen("ledge1") + 1;
            GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, ledge_gizmotype_id, value);
            if (gizmo != NULL) {
                ledge1 = gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "ledge2")) != NULL) {
            value += NuStrLen("ledge2") + 1;
            GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, ledge_gizmotype_id, value);
            if (gizmo != NULL) {
                ledge2 = gizmo->object;
            }
        } else if ((value = NuStrIStr(params[i], "ledge_dir")) != NULL) {
            value += NuStrLen("ledge_dir") + 1;
            ledge_dir = (i32)AIParamToFloat(process, value);
        } else if ((value = NuStrIStr(params[i], "climb_locator=")) != NULL) {
            value += NuStrLen("climb_locator=");
            climb = AIPathFindLocator(sys, value);
        }
    }
    if (from != NULL && to != NULL) {
        void *cnx = AIPAthFindPathCnx(sys, path, from, to, &first_time);
        if (cnx != NULL) {
            if (both) {
                first_time = 0xff;
            }
            if (grapple != NULL) {
                AIPATHCNXHELPER_s *helper =
                    FUN_005c5850((struct Unk5e2220Table *)WORLD->ai_path_cnx_helper_sys, (i32)cnx, first_time, (i32)grapple, 1);
                if (helper != NULL) {
                    helper->jump_off_dy = jump_off_dy;
                }
            } else if (climb != NULL) {
                AddClimbHelper(WORLD, (AIPATHCNX_s *)cnx, climb);
            } else if (ledge1 != NULL || ledge2 != NULL) {
                first_time = 0xff;
                AddLedgeHelper(WORLD, (struct Unk5e1f10Link *)cnx, first_time, (i32)ledge1, (i32)ledge2, ledge_dir);
            }
        }
    }
    return 1;
}

u32 Unk_InlineUser_0045bbb0(char *name) {
    return ParseAIPathCnxFlag(name);
}

static Unk0045c920Node *Unk_0045c920(Unk0045c920Path *path, i32 index, f32 *distance) {
    *distance = 0.0f;
    Unk0045c920Node *node = &path->nodes[index];
    while (node != NULL && !(node->flags & 1)) {
        Unk00461f70Cnx *cnx = node->cnx[path->routes[index][node->goal]];
        if (index == cnx->node_a) {
            index = cnx->node_b;
        } else {
            index = cnx->node_a;
        }
        *distance += cnx->length;
        node = &path->nodes[index];
    }
    if (node != NULL && (node->flags & 1)) {
        return node;
    }
    *distance = 1e9f;
    return NULL;
}

i32 Unk_InlineUser_0045c920(Unk0045c920Path *a, Unk0045c920Path *b, i32 i, i32 j) {
    f32 first;
    f32 second;
    Unk0045c920Node *m = Unk_0045c920(a, i, &first);
    Unk0045c920Node *n = Unk_0045c920(b, j, &second);
    return m != n && first < second;
}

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

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
