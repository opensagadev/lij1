// legogame/hubband_unk.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/numtl.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

#include "lb1/gameapi/timer_unk.h"

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

struct HubBandArea {
    struct UnkAIArea *areas[8];          // 0x00
    struct AIPATH_s *paths[8];           // 0x20
    struct AILOCATOR_s *locators[8][4];  // 0x40
    i16 area;                            // 0xc0
    i16 wc2;                             // 0xc2
    i16 table_count;                     // 0xc4
    i16 counter_count;                   // 0xc6
    i32 ic8;                             // 0xc8
    i32 icc;                             // 0xcc
    i32 id0;                             // 0xd0
    struct GIZAIMESSAGE_s *area_message; // 0xd4
    struct GIZAIMESSAGE_s *serving;      // 0xd8
    struct AILOCATOR_s *counters[2][4];  // 0xdc
    struct AILOCATOR_s *tables[8];       // 0xfc
    struct AILOCATOR_s *serve_player;    // 0x11c
};

extern HubBandArea g_unk009c2f20;
struct GIZOBSTACLE_s;
struct GIZOBSTACLESYS_s;
GIZOBSTACLE_s *GizObstacle_FindByName(GIZOBSTACLESYS_s *system, char *name);
struct nuvec_s;

#include "lb1/gameapi/fade_unk.h"
struct GAMESAVE_s;
extern "C" GAMESAVE_s Game;

#include <stddef.h>
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int sprintf(char *buf, const char *fmt, ...);

#include "lb1/gameapi/menu_unk.h"

#include "lb1/gameapi/area_unk.h"

#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/gamelib/listman.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "nu2api/nucore/nuvuvectype.h"

struct GameObject_s;

struct nuhspecial_s;
struct nuhspecial_s;
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" GameObject_s *Player[8];

struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;
extern "C" GIZAIMESSAGESYS_s *gizaimessagesys;

struct GIZOBSTACLE_s {
    char name[0x10];   // 0x00
    nuvec_s position;  // 0x10
    nuvec_s position2; // 0x1c
    u8 pad28[0xc4 - 0x28];
    u32 flags; // 0xc4
};
struct AIANTINODE;

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/leveldata_unk.h"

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
struct AIPATHSYS_s;
struct AICREATURE_s;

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
    nugscn_s *scene;       // 0x16a0
};

#include "legoapi/actions/movement/climbing.h"
struct AIPATHCNX_s;
extern GameObject_s *player;
extern "C" i32 HIGHGAMEOBJECT;

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, i32 checks, i32 ground);

struct AIPATHROUTE_s;
struct AIPATHNODELINK_s;

struct AIPATHNODE_s;
char *g_unk00914454[8] = {"MAINROOM", "LIBRARY", "THEATRE", "OFFICE", "CLASSROOM", "GARDEN", "MAILROOM", "HALL"};
i32 g_unk00914474[9] = {-1, 2, 4, 8, 16, -1, 64, -1, 256};
f32 g_unk00914498 = 5.0f;

extern GIZOBSTACLE_s *LevGizObst[];

void FUN_004a4870(WORLDINFO_s *world) {
    g_unk009c2f20.area = -1;
    LevGizObst[0] = GizObstacle_FindByName(*(GIZOBSTACLESYS_s **)((char *)world + 0x4780), "BandDoor_Open");
}

void FUN_004a4610(WORLDINFO_s *world);
void FUN_004a4870(WORLDINFO_s *world);
void FUN_004a5020(WORLDINFO_s *world);
struct AICREATURE_s;

extern char *g_unklb1x00ab364c;
extern i32 HIGHGAMEOBJECT;

struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
extern "C" int sprintf(char *buf, const char *fmt, ...);
UnkAIArea *AISysFindArea(AISYS_s *sys, char *name);
extern "C" AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);
extern "C" AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
extern "C" GIZAIMESSAGESYS_s *gizaimessagesys;
extern "C" GIZAIMESSAGE_s *SetGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, f32 value, GIZAIMESSAGE_s *out);

void FUN_004a4610(WORLDINFO_s *world) {
    char name[32];
    i32 i;
    i32 j;
    memset(&g_unk009c2f20, 0, sizeof(g_unk009c2f20));
    for (i = 0; i < 8; i++) {
        g_unk009c2f20.areas[i] = AISysFindArea(UAT(world, 0x2bc4, AISYS_s *), g_unk00914454[i]);
        g_unk009c2f20.paths[i] = AISysFindPath(UAT(world, 0x2bc4, AISYS_s *), g_unk00914454[i]);
        for (j = 0; j < 4; j++) {
            sprintf(name, "%s_%d", g_unk00914454[i], j + 1);
            g_unk009c2f20.locators[i][j] = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), name);
        }
    }
    g_unk009c2f20.area = -1;
    g_unk009c2f20.area_message = SetGizAIMessage(gizaimessagesys, "Area", 0.0f, 0);
    g_unk009c2f20.serving = SetGizAIMessage(gizaimessagesys, "ServingCustomer", 0.0f, 0);
    g_unk009c2f20.counter_count = 0;
    for (i = 0; i < 4; i++) {
        sprintf(name, "CounterA_%d", i);
        g_unk009c2f20.counters[0][i] = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), name);
        sprintf(name, "CounterB_%d", i);
        g_unk009c2f20.counters[1][i] = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), name);
        if (g_unk009c2f20.counters[0][i] == 0 || g_unk009c2f20.counters[1][i] == 0) {
            break;
        }
        g_unk009c2f20.counter_count++;
    }
    g_unk009c2f20.serve_player = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), "ServePlayer");
    g_unk009c2f20.table_count = 0;
    for (i = 0; i < 8; i++) {
        g_unk009c2f20.tables[i] = 0;
    }
}

i32 FUN_004a48a0(void) {
    if (*(u32 *)(*(char **)((char *)WORLD + 0x12c) + 0x64) & 0x1000000) {
        return g_unk009c2f20.area;
    }
    return -1;
}

i32 FUN_004a48d0(void) {
    if (FUN_004a48a0() == 5) {
        return 1;
    }
    return 0;
}

i32 Unk_004a4910(void) {
    return 0;
}

void Unk_004a4920(void) {
}

extern i32 CHARCOUNT;
extern i32 HIGHGAMEOBJECT;
extern char *apicharsys;
extern char *g_unklb1x00ab364c;
extern i16 g_unk00908aac;
extern i16 g_unk00908a90;
extern i16 g_unk00908818;
extern i16 g_unk0090881c;
extern i16 g_unk00908730;
extern i16 g_unk00908ab8;
extern i16 g_unk00908ab4;
extern i16 g_unk00908a30;
extern i32 g_unk00acc978;

static void BandGetFreeCharacters(i16 *list) {
    i32 i;
    for (i = 0; i < CHARCOUNT; i++) {
        list[i] = (*(i16 **)(apicharsys + 0x1c))[i];
    }
    char *object = g_unklb1x00ab364c;
    for (i = 0; i < HIGHGAMEOBJECT; i++, object += 0x15b0) {
        if (object[0x1fc] & 1) {
            list[*(i16 *)(object + 0x150c)] = -1;
        }
    }
    if (g_unk00908aac != -1) {
        list[g_unk00908aac] = -1;
    }
    if (g_unk00908a90 != -1) {
        list[g_unk00908a90] = -1;
    }
    if (g_unk00908818 != -1) {
        list[g_unk00908818] = -1;
    }
    if (g_unk0090881c != -1) {
        list[g_unk0090881c] = -1;
    }
    if (g_unk00908730 != -1) {
        list[g_unk00908730] = -1;
    }
    if (g_unk00acc978 == 0) {
        if (g_unk00908ab8 != -1) {
            list[g_unk00908ab8] = -1;
        }
        if (g_unk00908ab4 != -1) {
            list[g_unk00908ab4] = -1;
        }
        if (g_unk00908a30 != -1) {
            list[g_unk00908a30] = -1;
        }
    }
}

u32 NuRandInt(void);
extern u32 g_unk009ace85c;
i32 FUN_006018e0(u32 mask, i32 id);

static i32 BandPickCharacter(i16 *list) {
    i32 candidates[340];
    i32 count = 0;
    i32 i;
    for (i = 0; i < CHARCOUNT; i++) {
        if (i == g_unk00908a30 && *(u8 *)((char *)&Game + 0x785f) == 0 && *(u8 *)((char *)&Game + 0x78bf) == 0) {
            i++;
        }
        if (list[i] != -1) {
            candidates[count++] = i;
        }
    }
    if (count != 0) {
        i32 pick = NuRandInt() % count;
        i32 slot = 0;
        for (u32 mask = 1; mask < g_unk009ace85c; mask *= 2) {
            if (mask == g_unk00914474[slot]) {
                for (i = 0; i < count; i++) {
                    i32 id = candidates[i];
                    if (id == FUN_006018e0(mask, id)) {
                        g_unk00914474[slot] = -1;
                        return id;
                    }
                }
            }
            slot++;
        }
        return candidates[pick];
    }
    if (g_unk00acc978 != 0) {
        i32 n;
        if ((*(u8 *)((char *)&Game + 0x7862) != 0 || *(u8 *)((char *)&Game + 0x78c2) != 0) && g_unk00908a30 != -1 &&
            (*(i16 **)(apicharsys + 0x1c))[g_unk00908a30] != -1) {
            candidates[0] = g_unk00908a30;
        }
        n = 0;
        if (g_unk00908ab8 != -1 && (*(i16 **)(apicharsys + 0x1c))[g_unk00908ab8] != -1) {
            candidates[n++] = g_unk00908ab8;
        }
        if (g_unk00908ab4 != -1 && (*(i16 **)(apicharsys + 0x1c))[g_unk00908ab4] != -1) {
            candidates[n++] = g_unk00908ab4;
        }
        if (n != 0) {
            return candidates[NuRandInt() % n];
        }
    }
    return -1;
}

i32 FUN_004a4c90(void) {
    i16 list[340];
    BandGetFreeCharacters(list);
    return BandPickCharacter(list);
}

struct TORPEDOPACKET_s;
extern "C" GIZAIMESSAGE_s *SetGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, f32 value, GIZAIMESSAGE_s *out);

struct HubPlayerStart {
    nuvec_s *position; // 0x00
    u8 unk_04[0xc];
};

extern "C" HubPlayerStart PlayerStart[8];
extern GameObject_s *player;
i32 CheckPosAIArea(struct UnkAIArea *area, nuvec_s *position, f32 tolerance);
extern "C" i32 AISysSetLevelPath(AISYS_s *sys, const char *name);
void AISysCharacterSetPath(AIPACKET_s *packet, struct AIPATHSET_s *path);
void FreeTorpedoPacket(TORPEDOPACKET_s **packet);
void RemoveGameObject(GameObject_s *object, i32 unused);

static void HubBand_UpdateArea(WORLDINFO_s *world) {
    i32 area;
    i32 i;
    char name[32];
    i16 list[340];
    if (player != 0) {
        area = -1;
        for (i = 0; i < 8; i++) {
            if (CheckPosAIArea((UnkAIArea *)g_unk009c2f20.areas[i], PlayerStart[((i8 *)player)[0x24c]].position, 0.0f) != 0) {
                area = i;
                break;
            }
        }
        if (area != -1 && area != g_unk009c2f20.area) {
            g_unk009c2f20.area = area;
            g_unk00914474[1] = 2;
            g_unk00914474[2] = 4;
            g_unk00914474[3] = 8;
            g_unk00914474[4] = 0x10;
            g_unk00914474[6] = 0x40;
            g_unk00914474[8] = 0x100;
            if (g_unk009c2f20.paths[(i16)area] != 0 &&
                AISysSetLevelPath(UAT(world, 0x2bc4, AISYS_s *), (char *)g_unk009c2f20.paths[(i16)area]) != 0) {
                for (i = 0; i < 8; i++) {
                    char *object = (char *)Player[i];
                    if (object != 0 && object[0x1fc] & 1) {
                        AIPACKET_s *packet = (AIPACKET_s *)(object + 0x290);
                        AISysCharacterSetPath(packet, *(AIPATHSET_s **)(*(char **)((char *)UAT(world, 0x2bc4, AISYS_s *) + 0x21c) + 8));
                        AISysGetCharacterPathPos(UAT(world, 0x2bc4, AISYS_s *), (GameObject_s *)object, packet, 0xff,
                                                 *(i8 *)(object + 0x24d));
                    }
                }
            }
            BandGetFreeCharacters(list);
            char *object = g_unklb1x00ab364c;
            for (i = 0; i < HIGHGAMEOBJECT; i++, object += 0x15b0) {
                if (object[0x1fc] & 1 && *(i8 *)(object + 0x24c) == -1 && *(i8 *)(object + 0x3c8) == -1) {
                    *(i32 *)(object + 0x1328) = 0;
                    FreeTorpedoPacket((TORPEDOPACKET_s **)(object + 0x1134));
                    RemoveGameObject((GameObject_s *)object, 1);
                }
            }
            g_unk009c2f20.wc2 = 0;
            g_unk009c2f20.icc = 0;
            g_unk009c2f20.id0 = 0;
            SetGizAIMessage(gizaimessagesys, "ServingCustomer", 0.0f, g_unk009c2f20.serving);
            if (g_unk009c2f20.area_message != 0) {
                *(f32 *)((char *)g_unk009c2f20.area_message + 0x28) = g_unk009c2f20.area;
            }
            g_unk009c2f20.table_count = 0;
            for (i = 0; i < 8; i++) {
                if (g_unk009c2f20.area != 0) {
                    sprintf(name, "Table%d_%d", g_unk009c2f20.area, i);
                } else {
                    sprintf(name, "Table_%d", i);
                }
                g_unk009c2f20.tables[i] = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), name);
                if (g_unk009c2f20.tables[i] == 0) {
                    break;
                }
                g_unk009c2f20.table_count++;
            }
        }
    }
}

void Unk_InlineUser_004a4ce0(WORLDINFO_s *world) {
    HubBand_UpdateArea(world);
}

i32 Unk_InlineUser_004a4a90(i16 *list) {
    return BandPickCharacter(list);
}

extern i32 g_unk00909308;
void FUN_004ea1b0(WORLDINFO_s *world);
extern "C" i32 netclient;
extern u8 aicreature_sets_alive[];

void FUN_004a5020(WORLDINFO_s *world) {
    if (g_unk00909308 != -1) {
        FUN_004ea1b0(world);
        g_unk00909308 = -1;
    }
    if (netclient == 0 && g_unk009c2f20.area == -1) {
        HubBand_UpdateArea(world);
    }
    if (netclient == 0 && LevGizObst[0] != 0) {
        if (aicreature_sets_alive[2] != 0) {
            UAT(LevGizObst[0], 0xc4, u32) |= 0x2000;
            UAT(LevGizObst[0], 0xc4, u32) &= ~0x4000;
        } else {
            UAT(LevGizObst[0], 0xc4, u32) &= ~0x2000;
            UAT(LevGizObst[0], 0xc4, u32) |= 0x4000;
        }
    }
}

void Unk_InlineUser_004a4930(i16 *list) {
    BandGetFreeCharacters(list);
}

f32 Condition_BandDoor(AISYS_s *sys, void *process, AIPACKET_s *packet, char *name, i32 value) {
    if (g_unk009c2f20.area == value) {
        return 1.0f;
    }
    return 0.0f;
}

extern "C" i32 NuStrICmp(const char *a, const char *b);

i32 FUN_004a50e0(char *a, char *name) {
    if (name != 0) {
        for (i32 i = 0; i < 8; i++) {
            if (NuStrICmp(name, g_unk00914454[i]) == 0) {
                return i;
            }
        }
    }
    return -1;
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *player;
