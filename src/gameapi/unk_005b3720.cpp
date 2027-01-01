// gameapi/unk_005b3720.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gamelib/terrain_init.h"
#include <stdio.h>
#include <string.h>
struct WORLDINFO_s;

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"

typedef struct AREADATA_s {
    u8 pad0[0x7c - 0x0];
    u32 flags; // 0x7c
    u8 b80;    // 0x80
    u8 pad81[0x8a - 0x81];
    i8 episode_index; // 0x8a
    u8 pad8b[0xac - 0x8b];
} AREADATA;

typedef struct LEVELPROGRESS_s {
    unsigned char scene_progress[0x2800];
    u32 flags; // 0x2800
    u8 pad2804[0x2e40 - 0x2804];
} LEVELPROGRESS;

struct CutSceneRecord_unk {
    u32 pad0;
    void *instance;
};

struct cutsys_s {
    CutSceneRecord_unk **records;
    i32 count;
};

struct APIOBJECTSYS_s {
    u32 pad0;
    void *objects; // 0x4
};

typedef struct PORTALDOOR_s {
    u32 pad0[3];
    u16 flags; // 0xc
    u16 pade;
} PORTALDOOR;

typedef struct WORLDINFO_s { // size 0x5330
    char name[0x80];
    char config_file[0x80]; // 0x80
    u32 buffer_start;       // 0x100
    u32 giz_buffer;         // 0x104
    void *giz_buffer_end;   // 0x108
    u32 pad10c;
    i32 unk110;
    i32 loaded;      // 0x114
    i32 initialized; // 0x118
    i32 reset_flags; // 0x11c
    i32 level_idx;   // 0x120
    i32 area_index;  // 0x124
    i32 episode_index;
    LEVELDATA *current_level;      // 0x12c
    AREADATA *area;                // 0x130
    LEVELPROGRESS *level_progress; // 0x134
    u8 pad138[0x140 - 0x138];
    struct WorldScene_s *current_gscn; // 0x140
    void *unk144;
    void *unk148;
    u8 pad14c[0x164 - 0x14c];
    unsigned char scene_progress[0x2800]; // 0x164
    void *terrain;                        // 0x2964
    u8 pad2968[0x2978 - 0x2968];
    void *icons_scene; // 0x2978
    u8 pad297c[0x29a0 - 0x297c];
    APIOBJECTSYS_s *object_sys; // 0x29a0
    u8 room_visibility_flag;    // 0x29a4
    u8 rooms_visible[0x100];    // 0x29a5
    u8 pad2aa5[0x2aa8 - 0x2aa5];
    u8 *rooms_visible_ptr; // 0x2aa8
    i32 page_pp;           // 0x2aac
    i32 page_part;         // 0x2ab0
    i32 page_anim;         // 0x2ab4
    i32 page_grass;        // 0x2ab8
    u32 pad3334;
    struct cutsys_s *cutscene_sys; // 0x2ac0
    u32 rtl_set;                   // 0x2ac4
    unsigned char p9c45e4[0x47a8 - 0x2af8];
    struct DOOR_s *doors; // 0x4778
    i32 door_count;       // 0x477c
    u8 pad4780[0x518c - 0x4780];
    PORTALDOOR *portal_doors; // 0x518c
    i32 portal_door_count;    // 0x5190
    u8 pad5194[0x52d4 - 0x5194];
    i32 belt_active; // 0x52d4
    u32 ripple_mtls; // 0x52d8
    u8 gap52dc[0x5328 - 0x52dc];
    struct vufnt_s *font;
    u8 pad532c[0x5330 - 0x532c];
} WORLDINFO;

// Only the room table is evidenced (WorldInfo_UpdateRoomVisibility).
struct WorldScene_s {
    unsigned char pad0[0x74];
    i32 num_rooms; // 0x74
    u8 *rooms;     // 0x78, 0x18 bytes per room, byte 0x10 bit 2 = visible
};

extern "C" WORLDINFO WorldInfo[]; // 0xa660 bytes in all
WORLDINFO *WORLD = &WorldInfo[0];

// from saga legoapi/world/world.cpp
extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void) {
    return WORLD;
}

extern "C" WORLDINFO *LWORLD;

// from lb1 gameapi/terrain_unk.cpp
WORLDINFO *WorldInfo_CurrentlyLoading(void) {
    return LWORLD;
}

extern "C" WORLDINFO *LWORLD;

extern "C" WORLDINFO *LWORLD;

void Unk_005b3740(void) {
}

i32 WorldInfo_OtherLevel(WORLDINFO *world) {
    WORLDINFO *other = &WorldInfo[0];
    if (world == &WorldInfo[0]) {
        other = &WorldInfo[1];
    }
    if (other->loaded != 0) {
        return other->level_idx;
    }
    return -1;
}

extern "C" void SetUnk00a23770(void *value);

void Unk_00556ef0(void);

extern "C" void SetUnk00a23778(void *value);

void WorldInfo_Register(WORLDINFO *world) {
    SetUnk00a23770(world->current_gscn);
    ((void (*)(void *))Unk_00556ef0)(world->current_gscn);
    SetUnk00a23778(world->terrain);
}

void WorldInfo_UpdateRoomVisibility(WORLDINFO *world, i32 param) {
    u8 *vis = world->rooms_visible;
    world->room_visibility_flag = 1;
    world->rooms_visible_ptr = vis;
    memset(vis, 0, 0x100);
    WorldScene_s *gscn;
    i32 count;
    if (param == 0 && (gscn = world->current_gscn) != 0 && (count = gscn->num_rooms) > 0) {
        u8 *room = gscn->rooms;
        u8 *out = world->rooms_visible_ptr;
        for (i32 i = 0; i < count; i++) {
            *out = (room[0x10] >> 2) & 1;
            room += 0x18;
            out++;
        }
    }
}

extern "C" i32 NuFileExists(char *name);
i32 edanimLoadPage(char *path, struct nugscn_s *scene, void *terrain);

// from lb1 gameapi/terrain_unk.cpp
void WorldInfo_LoadObjectAnimFile(WORLDINFO *world) {
    if (world->page_anim == -1) {
        char path[256];
        sprintf(path, "%s.anm", world->config_file);
        if (NuFileExists(path)) {
            world->page_anim = ((i32(*)(char *, void *))edanimLoadPage)(path, world->current_gscn);
        }
    }
}

#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/nu2api_types.h"

struct WorldScene110 {
    char pad0[0x110];
    i32 f110;
};

struct WorldView140 {
    char pad0[0x140];
    WorldScene110 *scene;
};

extern i32 g_unk00ace8c8;

void NuPortalInit(void);

void NuPortalVisibility(WorldScene110 *);
struct nugscn_s;

void FUN_006c6fd0(nugscn_s *);

void FUN_005b38a0(WorldView140 *w) {
    if (w->scene != 0) {
        if (g_unk00ace8c8 == 0 && w->scene->f110 == 0) {
            NuPortalInit();
            NuPortalVisibility(w->scene);
            WorldInfo_UpdateRoomVisibility((WORLDINFO *)w, 0);
        }
        FUN_006c6fd0((nugscn_s *)w->scene);
        if (w->scene->f110 != 0) {
            WorldInfo_UpdateRoomVisibility((WORLDINFO *)w, 0);
        }
    }
}

struct CustomiserOwnerView;
i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
struct CustOwner00612c20;
void FUN_005f60b0(CustOwner00612c20 *owner);
class InteractiveDisplay;

class InteractiveDisplayManager {
  public:
    InteractiveDisplayManager();
    static void AddDisplay(InteractiveDisplay *display);
    static void InitializeLevel(WORLDINFO_s *world);
    static void ActivateLevel(WORLDINFO_s *world);
    static void DumpLevel(WORLDINFO_s *world);
    void UpdateInputs();
    void UpdateInternal(f32 dt);
    static InteractiveDisplay *GetTransitioningDisplay();
    static InteractiveDisplay *GetCameraTarget();
    void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
    static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
    static i32 NumDisplaysOfClassRegistered(char const *name);
    static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
    static void Render(i32 scene);
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static InteractiveDisplay *IsDisplayOfClassRegistered(char const *name);

    // Defined in credits_unk.cpp.
    // GLOBAL: LEGOBATMAN 0x00aca638
    static InteractiveDisplayManager m_oSingleton;

    InteractiveDisplay *displays[16]; // 0x00
    i32 count;                        // 0x40
    f32 time;                         // 0x44
    f32 f48;                          // 0x48
    f32 f4c;                          // 0x4c
    f32 f50;                          // 0x50
    i32 i54;                          // 0x54, confirm pressed
    i32 i58;                          // 0x58, cancel pressed
    i32 level_load_render;            // 0x5c
    i32 i60;                          // 0x60
};

void NuQFntDestroy(struct vufnt_s *fontp);
struct Unk665f10;
void FUN_0063d780(Unk665f10 *o);
void ClearLinkedCutSceneMusic(void *context);
struct Unk647660Obj;
void CharacterMiniKits_Dump(Unk647660Obj *o);
struct Unk00648040Obj;
void FUN_00648040(Unk00648040Obj *o);
struct CSWORLD_s;
void CharScenes_LevelDump(CSWORLD_s *world);
void CutScenes_Destroy(cutsys_s *system);
void NuGScnRemove(nugscn_s *obj);
void edppStopPage(i8 page);
void edppClearPage(i8 page);
void edpartStopPage(char page);
void FUN_0057bf90(char page);
void edgraStopPage(i8 page);
void edgraClearPage(i8 page);
extern "C" void edanimStopPage(i32 page);
void FUN_00575c00(i32 page);
struct CutsceneOwner_s;
void FUN_005ff8f0(CutsceneOwner_s *o);
extern int g_unk00915eb0;
extern i32 g_unk00a0a48c[8];
extern i32 edpart_page_stop[];
void FUN_00708810(int *obj, int idx);
struct RippleMtlOwner;
void FUN_0062c3c0(RippleMtlOwner *owner);

struct LightningMtlView {
    void DestroyMtls();
};

// from lb1 gameapi/terrain_unk.cpp
void WorldInfo_Dump(WORLDINFO *world) {
    if (world->unk110 == 0) {
        return;
    }
    if (CustomiserEntryLoaded((CustomiserOwnerView *)world)) {
        FUN_005f60b0((CustOwner00612c20 *)world);
    }
    if (world->current_level != NULL) {
        void (*dump_fn)(WORLDINFO *) = (void (*)(WORLDINFO *))world->current_level->fns[9];
        if (dump_fn != NULL) {
            dump_fn(world);
        }
    }
    if (world->font != NULL) {
        NuQFntDestroy(world->font);
        world->font = NULL;
    }
    FUN_0063d780((Unk665f10 *)world);
    if (world->cutscene_sys != NULL) {
        for (i32 i = 0; i < world->cutscene_sys->count; ++i) {
            ClearLinkedCutSceneMusic(world->cutscene_sys->records[i]->instance);
        }
    }
    CharacterMiniKits_Dump((Unk647660Obj *)world);
    CharScenes_LevelDump((CSWORLD_s *)world);
    CutScenes_Destroy(world->cutscene_sys);
    if (world->icons_scene != NULL) {
        NuGScnRemove((nugscn_s *)world->icons_scene);
        world->icons_scene = NULL;
    }
    if (world->page_pp != -1) {
        edppStopPage((i8)(u8)world->page_pp);
        edppClearPage((i8)(u8)world->page_pp);
    }
    if (world->page_part != -1) {
        edpartStopPage((u8)world->page_part);
        FUN_0057bf90((u8)world->page_part);
    }
    if (world->page_grass != -1) {
        edgraStopPage((i8)(u8)world->page_grass);
        edgraClearPage((i8)(u8)world->page_grass);
    }
    if (world->page_anim != -1) {
        edanimStopPage(world->page_anim);
        FUN_00575c00(world->page_anim);
    }
    FUN_005ff8f0((CutsceneOwner_s *)world);
    if (g_unk00915eb0 == 0) {
        for (i32 i = 2; i < 8; ++i) {
            if (g_unk00a0a48c[i] != 0) {
                edppStopPage((i8)i);
                edppClearPage((i8)i);
            }
        }
        for (i32 j = 1; j < 8; ++j) {
            if (edpart_page_stop[j] != 0) {
                edpartStopPage((u8)j);
                FUN_0057bf90((u8)j);
            }
        }
    }
    FUN_00708810((int *)((u8 *)world + 0x528c), 0);
    FUN_0062c3c0((RippleMtlOwner *)world);
    if (world->current_gscn != NULL) {
        NuGScnRemove((nugscn_s *)world->current_gscn);
        world->current_gscn = NULL;
    }
    if (world->unk148 != NULL) {
        NuGScnRemove((nugscn_s *)world->unk148);
        world->unk148 = NULL;
    }
    if (world->unk144 != NULL) {
        NuGScnRemove((nugscn_s *)world->unk144);
        world->unk144 = NULL;
    }
    world->unk110 = 0;
}

struct Line005c8350 {
    f32 x0, y0, z0, x1, y1, z1;
};

struct Wall005b3b40 {
    char pad0[8];
    Line005c8350 *line;
};

struct World005c8350 {
    u8 gap0[0x2ad4 - 0x0];
    Wall005b3b40 **walls;
};

extern i32 g_unk00963190;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);
i32 InsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1);

// from lb1 gameapi/terrain_unk.cpp
extern i32 g_unk00933e9c;

static i32 FUN_005b3b40(World005c8350 *world, nuvec_s *in_pos, i32 a, i32 b) {
    Wall005b3b40 *wall;
    nuvec_s pos;
    if (g_unk00963190 != -1 && (wall = world->walls[g_unk00963190]) != NULL) {
        if (in_pos != NULL) {
            pos = *in_pos;
        } else if (!Players_AveragePos(&pos, NULL)) {
            return 0;
        }
        Line005c8350 *l = wall->line;
        if (InsideLineXZ(pos.x, pos.z, l->x0, l->z0, l->x1, l->z1)) {
            g_unk00933e9c = a;
        } else {
            g_unk00933e9c = b;
        }
        return 1;
    }
    return 0;
}

i32 Unk_InlineUser_005b3b40(World005c8350 *world, nuvec_s *in_pos, i32 a, i32 b) {
    return FUN_005b3b40(world, in_pos, a, b);
}

struct DOOR_s {
    unsigned char pad0[0xd4];
    nuvec_s pos; // 0xd4
    unsigned char pade0[0x128 - 0xe0];
};

#define LOG_INFO(...)
